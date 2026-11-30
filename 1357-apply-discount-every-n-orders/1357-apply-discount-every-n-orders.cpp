class Cashier {
public:
    int n, discount;
    int count = 0;

    unordered_map<int, int> mp;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        // Store product ID and price in Hash Map
        for (int i = 0; i < products.size(); i++) {
            mp[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {

        count++;

        double total = 0;

        // Calculate total bill
        for (int i = 0; i < product.size(); i++) {

            total += mp[product[i]] * amount[i];
        }

        // Apply discount after every n customers
        if (count % n == 0) {
            total = total * (100 - discount) / 100.0;
        }

        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */