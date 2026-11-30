class Cashier {
private:
    int n;
    int discount;
    int customerCount;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        
        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        double totalBill = 0.0;
        
        for (int i = 0; i < product.size(); i++) {
            totalBill += (double)priceMap[product[i]] * amount[i];
        }
        
        if (customerCount % n == 0) {
            totalBill = totalBill * ((100.0 - discount) / 100.0);
        }
        
        return totalBill;
    }
};