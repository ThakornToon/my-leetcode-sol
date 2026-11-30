class Cashier {
private:
    int n;
    int discount;
    long long customer_count;
    unordered_map<int, int> price_map;  // {id, price}

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) 
        : n(n), discount(discount), customer_count(0) {
        price_map.reserve(products.size());
        for (size_t i = 0; i < products.size(); ++i) {
            price_map[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ++customer_count;
        long long subtotal = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += (long long)(price_map[product[i]]) * amount[i];
        }

        double total = (double)(subtotal);
        if (customer_count % n == 0) {
            total = total * (100.0 - discount) / 100.0;
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */