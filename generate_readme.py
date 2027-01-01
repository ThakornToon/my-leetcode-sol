import os
import re
import urllib.parse
import requests

# ---------------------------------------------------------------
# 1) หาโฟลเดอร์ root ของ solutions (สแกนแบบ recursive จึงรองรับทุกโครงสร้าง)
#    เช่น solutions/<slug>/, solutions/problems/<slug>/,
#    solutions/<lang>/<slug>/, หรือไฟล์โค้ดวางตรง ๆ ใน solutions/
# ---------------------------------------------------------------
SCAN_ROOT = None
for cand in (os.environ.get("SOLUTIONS_PATH"), "solutions", "solutions/problems"):
    if cand and os.path.isdir(cand):
        SCAN_ROOT = cand
        break
if SCAN_ROOT is None:
    raise SystemExit("ข้อผิดพลาด: ไม่พบโฟลเดอร์ solutions")

# ชื่อโฟลเดอร์ภาษา (ถ้าโครงสร้างเป็น <slug>/<lang>/file จะใช้ชื่อโฟลเดอร์แม่แทน)
LANG_DIRS = {
    "python", "python3", "py", "cpp", "c++", "c", "java", "javascript", "js",
    "typescript", "ts", "go", "golang", "rust", "kotlin", "swift", "csharp",
    "c#", "ruby", "php", "scala", "dart", "sql", "mysql", "mssql", "oraclesql",
    "bash", "racket", "erlang", "elixir", "postgresql", "pythondata",
}
IGNORE_EXT = {".md", ".markdown"}


def normalize_key(s):
    return re.sub(r"[^a-z0-9]", "", s.lower())


def find_problem_entries(root):
    """คืน dict: normalized_key -> (ชื่อดิบ, path สัมพัทธ์จาก repo root)"""
    entries = {}

    def add(raw_name, path):
        key = normalize_key(raw_name)
        if not key:
            return
        path = path.replace(os.sep, "/")
        # ถ้าซ้ำ ให้เก็บ path ที่สั้นกว่า
        if key not in entries or len(path) < len(entries[key][1]):
            entries[key] = (raw_name, path)

    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [d for d in dirnames if not d.startswith((".", "__"))]
        files = [
            f for f in filenames
            if not f.startswith(".") and os.path.splitext(f)[1].lower() not in IGNORE_EXT
        ]
        if not files:
            continue
        if os.path.normpath(dirpath) == os.path.normpath(root):
            # ไฟล์โค้ดวางตรง ๆ ใน root: ใช้ชื่อไฟล์เป็นชื่อโจทย์
            for f in files:
                add(os.path.splitext(f)[0], os.path.join(dirpath, f))
        else:
            name = os.path.basename(dirpath)
            target = dirpath
            if name.lower() in LANG_DIRS:
                parent = os.path.dirname(dirpath)
                if os.path.normpath(parent) != os.path.normpath(root):
                    name = os.path.basename(parent)
                    target = parent
            add(name, target)
    return entries


entries = find_problem_entries(SCAN_ROOT)
print(f"สแกนจาก '{SCAN_ROOT}' พบโจทย์ทั้งหมด {len(entries)} ข้อ กำลังดึงข้อมูลโจทย์...")

# ---------------------------------------------------------------
# 2) ดึงข้อมูลโจทย์ (dataset สำหรับ tags + LeetCode API สำหรับโจทย์ที่ dataset ไม่มี)
# ---------------------------------------------------------------
HEADERS = {"User-Agent": "Mozilla/5.0 (compatible; leetcode-readme-generator)"}

tags_dataset_url = "https://raw.githubusercontent.com/WilliamZhang20/leetcode-clusters/master/data/problems.json"
try:
    response = requests.get(tags_dataset_url, timeout=20, headers=HEADERS)
    response.raise_for_status()
    data = response.json()
except (requests.RequestException, ValueError) as e:
    raise SystemExit(f"ข้อผิดพลาด: ไม่สามารถดึงข้อมูลโจทย์ได้ ({e})") from e

if not isinstance(data, dict) or not isinstance(data.get("problems"), list):
    raise SystemExit("ข้อผิดพลาด: รูปแบบข้อมูลโจทย์ที่ได้รับไม่ถูกต้อง")

print("กำลังจัดเตรียมข้อมูล Topics / Tags...")
tag_name_lookup = {t["slug"]: t["name"] for t in data.get("tags", [])}

problem_map = {}  # slug / normalized slug / normalized title -> info
tags_map = {}
id_map = {}       # id -> info


def register(info, tags):
    for k in (info["slug"], normalize_key(info["slug"]), normalize_key(info["title"])):
        problem_map.setdefault(k, info)
        if tags:
            tags_map.setdefault(k, tags)
    id_map.setdefault(info["id"], info)


for p in data["problems"]:
    try:
        qid = int(p["id"])
    except (KeyError, TypeError, ValueError):
        continue
    info = {
        "id": qid,
        "title": p["title"].strip(),
        "difficulty": p["difficulty"],
        "slug": p["slug"],
    }
    p_tags = [tag_name_lookup.get(t, t.title()) for t in p.get("tags", [])]
    register(info, p_tags)

dataset_count = len(id_map)

# เสริมจาก LeetCode API (ครอบคลุมโจทย์ใหม่ / Premium / database / shell ที่ dataset อาจไม่มี)
LEVEL = {1: "Easy", 2: "Medium", 3: "Hard"}
try:
    r = requests.get("https://leetcode.com/api/problems/all/", timeout=20, headers=HEADERS)
    r.raise_for_status()
    added = 0
    for pair in r.json().get("stat_status_pairs", []):
        stat = pair["stat"]
        slug = stat["question__title_slug"]
        if slug in problem_map:
            continue
        info = {
            "id": int(stat["frontend_question_id"]),
            "title": stat["question__title"].strip(),
            "difficulty": LEVEL.get(pair["difficulty"]["level"], "-"),
            "slug": slug,
        }
        register(info, [])
        added += 1
    print(f"เสริมข้อมูลจาก LeetCode API เพิ่ม {added} ข้อ (dataset มี {dataset_count} ข้อ)")
except Exception as e:  # ไม่ให้ล้มทั้งสคริปต์ถ้า API ถูกบล็อก
    print(f"คำเตือน: ดึงข้อมูลจาก LeetCode API ไม่ได้ ({e}) ใช้เฉพาะ dataset")

# ---------------------------------------------------------------
# 3) แมตช์โจทย์แต่ละข้อ
# ---------------------------------------------------------------
PREFIX_RE = re.compile(r"^(\d{1,5})[\s._-]+(.+)$")


def match_problem(raw_name):
    slug = raw_name.replace("_", "-").replace(" ", "-").lower()
    candidates = [slug, normalize_key(raw_name)]
    for c in candidates:
        if c in problem_map:
            return problem_map[c], c

    # ชื่อโฟลเดอร์ขึ้นต้นด้วยเลขข้อ เช่น 0001-two-sum
    m = PREFIX_RE.match(raw_name)
    if m:
        pid, rest = int(m.group(1)), m.group(2)
        rest_slug = rest.replace("_", "-").replace(" ", "-").lower()
        for c in (rest_slug, normalize_key(rest)):
            if c in problem_map:
                return problem_map[c], c
        if pid in id_map:
            info = id_map[pid]
            return info, info["slug"]
    return None, None


solved_problems = []
unmatched = []
seen_ids = {}

for key, (raw_name, path) in entries.items():
    link = f"[Code](./{urllib.parse.quote(path)})"
    info, tag_key = match_problem(raw_name)

    if info:
        if info["id"] in seen_ids:
            # โฟลเดอร์สองอันชี้ไปโจทย์เดียวกัน: นับครั้งเดียว
            continue
        seen_ids[info["id"]] = raw_name
        tags = tags_map.get(tag_key) or tags_map.get(info["slug"]) or []
        solved_problems.append({
            "id": info["id"],
            "title": info["title"],
            "difficulty": info["difficulty"],
            "tags": tags,
            "link": link,
        })
    else:
        unmatched.append(raw_name)
        solved_problems.append({
            "id": 9999,
            "title": raw_name,
            "difficulty": "-",
            "tags": [],
            "link": link,
        })

solved_problems.sort(key=lambda x: (x["id"], x["title"].lower()))
total_solved = len(solved_problems)


def generate_markdown_table(problem_list, include_difficulty=True):
    if include_difficulty:
        header = "| No | Name | Difficulty | Topics | Code Link |\n| :---: | :--- | :---: | :--- | :---: |\n"
    else:
        header = "| No | Name | Topics | Code Link |\n| :---: | :--- | :--- | :---: |\n"
    rows = []
    for p in problem_list:
        qid = p["id"] if p["id"] != 9999 else "-"
        tags_formatted = ", ".join(f"`{t}`" for t in p["tags"]) if p["tags"] else "-"
        if include_difficulty:
            rows.append(f"| {qid} | {p['title']} | {p['difficulty']} | {tags_formatted} | {p['link']} |")
        else:
            rows.append(f"| {qid} | {p['title']} | {tags_formatted} | {p['link']} |")
    return header + "\n".join(rows) + "\n"


easy_problems = [p for p in solved_problems if p["difficulty"] == "Easy"]
medium_problems = [p for p in solved_problems if p["difficulty"] == "Medium"]
hard_problems = [p for p in solved_problems if p["difficulty"] == "Hard"]

topic_to_problems = {}
for p in solved_problems:
    for t in p.get("tags", []):
        topic_to_problems.setdefault(t, []).append(p)

sorted_topics = sorted(topic_to_problems.keys(), key=lambda t: (-len(topic_to_problems[t]), t))


def to_anchor(text):
    s = text.lower().replace(" ", "-")
    return re.sub(r"[^a-z0-9\-_]", "", s)


# ---------------------------------------------------------------
# 4) สร้าง README.md
# ---------------------------------------------------------------
md = "# LeetCode Solutions\n\n"
md += '<a id="contents"></a>\n'
md += "## 📌 Contents\n\n"
md += "- [📖 My LeetCode Journey](#my-leetcode-journey)\n"
md += "- [📂 Browse Problems by Category](#browse-problems)\n"
md += f"- [📋 All Solved Problems ({total_solved} Problems)](#all-solved-problems)\n"
md += "- [⚙️ How to Set This Up Yourself](#how-to-set-this-up-yourself)\n\n"
md += "---\n\n"

md += '### <a id="my-leetcode-journey"></a>📖 My LeetCode Journey\n\n'
md += "- **April 8, 2025:** Started solving LeetCode problems as a new hobby during the school break.\n"
md += "- **May 24, 2025:** Successfully crossed the milestone of 50 solved problems!\n"
md += "- **June 4, 2025:** Successfully crossed the milestone of 100 solved problems!\n"
md += "- **July 17, 2025:** Successfully crossed the milestone of 300 solved problems!\n"
md += "- **December 10, 2025:** Successfully crossed the milestone of 500 solved problems!\n"
md += "- **End of 2025:** Reached a net total of 643 solved problems.\n"
md += "- **May 21, 2026:** Successfully crossed the milestone of 1,000 solved problems!\n"
md += "- **End of 2026:** Reached a net total of 1,325 solved problems.\n"
md += "- **Purpose:** This repository serves as a personal archive to store and showcase all the coding solutions I've submitted.\n\n"
md += "[⬆️ Back to Contents](#contents)\n\n"
md += "---\n\n"

md += '### <a id="browse-problems"></a>📂 Browse Problems\n\n'
md += f"- 🟢 **[Easy Problems ({len(easy_problems)})](./EASY.md)**\n"
md += f"- 🟡 **[Medium Problems ({len(medium_problems)})](./MEDIUM.md)**\n"
md += f"- 🔴 **[Hard Problems ({len(hard_problems)})](./HARD.md)**\n"
md += f"- 📚 **[Problems by Topics ({len(sorted_topics)} Topics)](./TOPICS.md)**\n\n"
md += "[⬆️ Back to Contents](#contents)\n\n"
md += "---\n\n"

md += f'### <a id="all-solved-problems"></a>📋 All Solved Problems ({total_solved} Problems)\n\n'
md += generate_markdown_table(solved_problems, include_difficulty=True)
md += "\n[⬆️ Back to Contents](#contents)\n\n"

md += "----\n\n"
md += '### <a id="how-to-set-this-up-yourself"></a>⚙️ How to Set This Up Yourself\n\n'
md += "If you want to sync your LeetCode submissions to GitHub and generate an organized README like this, follow these steps:\n\n"
md += "### 1. Automated Sync via GitHub Actions\n"
md += "1. Create a new GitHub repository (e.g., `leetcode-solutions`).\n"
md += "2. Get your LeetCode session cookies (`LEETCODE_SESSION` and `csrftoken`) from your browser's Developer Tools (`F12` -> Application -> Cookies -> `leetcode.com`).\n"
md += "3. In your GitHub repository, go to **Settings** -> **Secrets and variables** -> **Actions**, and add two repository secrets:\n"
md += "   - `LEETCODE_SESSION`\n"
md += "   - `CSRFTOKEN`\n"
md += "4. Create a GitHub Action workflow file at `.github/workflows/leetcode.yml` with the following configuration:\n\n"
md += """```yaml
name: Sync LeetCode

on:
  workflow_dispatch:
  schedule:
    - cron: "0 0 * * *"

jobs:
  build:
    runs-on: ubuntu-latest
    permissions:
      contents: write
    steps:
      - uses: actions/checkout@v4
      - uses: actions/setup-python@v5
        with:
          python-version: "3.x"
      - run: python -m pip install requests
      - uses: ThakornToon/leetcode-sync@master   # you can select a different repository if needed
        with:
          github-token: ${{ secrets.GITHUB_TOKEN }}
          leetcode-session: ${{ secrets.LEETCODE_SESSION }}
          leetcode-csrf-token: ${{ secrets.CSRFTOKEN }}
          destination-folder: "solutions"
      - run: python generate_readme.py
      - name: Commit and push generated README files
        run: |
          git config user.name "github-actions[bot]"
          git config user.email "41898282+github-actions[bot]@users.noreply.github.com"
          git add README.md EASY.md MEDIUM.md HARD.md TOPICS.md
          if ! git diff --cached --quiet; then
            git commit -m "Update generated LeetCode README files"
            git push
          else
            echo "No generated README changes to commit."
          fi
```

"""
md += "I initially used [`joshcai/leetcode-sync@v1.5`](https://github.com/joshcai/leetcode-sync) because I liked how it organized solution files and handled commits. I later ran into LeetCode API requests being blocked by Cloudflare, so I adapted the v1.5 code. You can find my adapted version at [`ThakornToon/leetcode-sync`](https://github.com/ThakornToon/leetcode-sync).\n\n"
md += "This Cloudflare issue is resolved in `leetcode-sync` v1.6 and later, but you will need to update `generate_readme.py` to work with those versions. I recommend using the latest version because it fixes fetching submissions for Premium problems. Some smaller improvements are still waiting for their pull requests to be merged. If you want to customize the project to your preferences, you can fork [`joshcai/leetcode-sync`](https://github.com/joshcai/leetcode-sync).\n\n"
md += "### 2. Generate README.md Automatically\n"
md += "You can use a Python script to scan your solution folders, fetch problem details (ID, title, difficulty) and topics from a public metadata dataset, sort them, and update your `README.md` automatically.\n\n"
md += "[⬆️ Back to Contents](#contents)\n\n"

with open("README.md", "w", encoding="utf-8") as f:
    f.write(md)

# ---------------------------------------------------------------
# 5) EASY / MEDIUM / HARD / TOPICS
# ---------------------------------------------------------------
easy_content = f"# 🟢 LeetCode Easy Problems ({len(easy_problems)})\n\n"
easy_content += "[⬅️ Back to All Problems](./README.md) | [Problems by Topics 📚](./TOPICS.md) | [Medium Problems 🟡](./MEDIUM.md) | [Hard Problems 🔴](./HARD.md)\n\n"
easy_content += generate_markdown_table(easy_problems, include_difficulty=False)
with open("EASY.md", "w", encoding="utf-8") as f:
    f.write(easy_content)

medium_content = f"# 🟡 LeetCode Medium Problems ({len(medium_problems)})\n\n"
medium_content += "[Easy Problems 🟢](./EASY.md) | [⬅️ Back to All Problems](./README.md) | [Problems by Topics 📚](./TOPICS.md) | [Hard Problems 🔴](./HARD.md)\n\n"
medium_content += generate_markdown_table(medium_problems, include_difficulty=False)
with open("MEDIUM.md", "w", encoding="utf-8") as f:
    f.write(medium_content)

hard_content = f"# 🔴 LeetCode Hard Problems ({len(hard_problems)})\n\n"
hard_content += "[Easy Problems 🟢](./EASY.md) | [Medium Problems 🟡](./MEDIUM.md) | [Problems by Topics 📚](./TOPICS.md) | [⬅️ Back to All Problems](./README.md)\n\n"
hard_content += generate_markdown_table(hard_problems, include_difficulty=False)
with open("HARD.md", "w", encoding="utf-8") as f:
    f.write(hard_content)

topics_content = f"# 📚 LeetCode Problems by Topics ({len(sorted_topics)} Topics)\n\n"
topics_content += "[⬅️ Back to All Problems](./README.md) | [Easy Problems 🟢](./EASY.md) | [Medium Problems 🟡](./MEDIUM.md) | [Hard Problems 🔴](./HARD.md)\n\n"
topics_content += "## Quick Navigation\n\n"
topics_content += "> Click on any topic to jump to its problem list.\n\n"
nav_links = [f"[`{t}` ({len(topic_to_problems[t])})](#{to_anchor(t)})" for t in sorted_topics]
topics_content += " · ".join(nav_links) + "\n\n"
topics_content += "---\n\n"

for t in sorted_topics:
    t_probs = sorted(topic_to_problems[t], key=lambda x: x["id"])
    anchor = to_anchor(t)
    topics_content += f'### <a id="{anchor}"></a>{t} ({len(t_probs)})\n\n'
    topics_content += "<details>\n"
    topics_content += f"<summary><b>View {len(t_probs)} problems</b></summary>\n\n"
    topics_content += "| No | Name | Difficulty | Code Link |\n"
    topics_content += "| :---: | :--- | :---: | :---: |\n"
    for p in t_probs:
        qid = p["id"] if p["id"] != 9999 else "-"
        topics_content += f"| {qid} | {p['title']} | {p['difficulty']} | {p['link']} |\n"
    topics_content += "\n[⬆️ Back to Top](#quick-navigation)\n\n"
    topics_content += "</details>\n\n"

with open("TOPICS.md", "w", encoding="utf-8") as f:
    f.write(topics_content)

# ---------------------------------------------------------------
# 6) สรุปผล / Diagnostics
# ---------------------------------------------------------------
no_tags = [p["title"] for p in solved_problems if not p["tags"] and p["id"] != 9999]
print("-" * 60)
print(f"โจทย์ที่พบทั้งหมด : {total_solved}")
print(f"Easy/Medium/Hard  : {len(easy_problems)}/{len(medium_problems)}/{len(hard_problems)}")
print(f"แมตช์ไม่ได้       : {len(unmatched)} {unmatched[:20]}{' ...' if len(unmatched) > 20 else ''}")
print(f"ไม่มี Topics      : {len(no_tags)} ข้อ (โจทย์ใหม่ที่ dataset ยังไม่มี)")
print("-" * 60)
print(
    f"สร้างไฟล์ README.md, EASY.md ({len(easy_problems)}), MEDIUM.md ({len(medium_problems)}), "
    f"HARD.md ({len(hard_problems)}), TOPICS.md ({len(sorted_topics)} topics) สำเร็จ!"
)
