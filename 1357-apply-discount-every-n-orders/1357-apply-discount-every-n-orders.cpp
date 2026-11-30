class Cashier {
public:
    int n, discount;
    int customers = 0;

    vector<int> products;
    vector<int> prices;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        this->products = products;
        this->prices = prices;
    }

    double getBill(vector<int> product, vector<int> amount) {
        customers++;

        double total = 0;

        // Traverse all products in the customer's order
        for (int i = 0; i < product.size(); i++) {

            // Search for the product ID
            for (int j = 0; j < products.size(); j++) {

                if (product[i] == products[j]) {

                    total += prices[j] * amount[i];

                    break;
                }
            }
        }

        // Apply discount after every n customers
        if (customers % n == 0) {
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