#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
struct Money {
    int nom;
    int kol;
};

vector<Money>Wallet(string str) {
    vector<Money> money_res;
    int position = 0;
    while (true) {
        int start = str.find('[', position);
        if (start == -1) break;
        int end = str.find(']', start);
        string data = str.substr(start + 1, end - start - 1);
        int comma = data.find(',');
        int nom = stoi(data.substr(0, comma));
        int cnt = stoi(data.substr(comma + 1));
        money_res.push_back({ nom, cnt });
        position = end + 1;
    }

    for (int i = 0; i < money_res.size() - 1; i++) {
        for (int j = i + 1; j < money_res.size(); j++) {
            if (money_res[i].nom > money_res[j].nom) {
                swap(money_res[i], money_res[j]);
            }
        }
    }
    return money_res;
}


vector<Money>MAX(vector<Money>& wallet, int amount) {
    vector<Money> res;
    int ost = amount;
    for (int i = wallet.size() - 1; i >= 0; i--) {
        int use = min(wallet[i].kol, ost / wallet[i].nom);
        if (use > 0) {
            res.push_back({ wallet[i].nom, use });
            ost -= use * wallet[i].nom;
        }
    }
    if (ost != 0) return {};
    for (int i = 0; i < res.size() / 2; i++) {
        swap(res[i], res[res.size() - 1 - i]);
    }
    return res;
}

vector<Money> MIN(vector<Money>& wallet, int amount) {
    vector<Money> res;
    int ost = amount;
    for (int i = 0; i < wallet.size(); i++) {
        int use = min(wallet[i].kol, ost / wallet[i].nom);
        if (use > 0) {
            res.push_back({ wallet[i].nom, use });
            ost -= use * wallet[i].nom;
        }
    }
    if (ost != 0) return {};
    return res;
}
vector<Money>UNIFORM(vector<Money>& wallet, int amount) {
    int n = wallet.size();
    vector<int>nom(n), maxK(n);
    for (int i = 0; i < n; i++) {
        nom[i] = wallet[i].nom;
        maxK[i] = wallet[i].kol;
    }


    for (int dif = 0; dif <= 50; dif++) {
        for (int min_kol = 0; min_kol <= 30; min_kol++) {
            int max_kol = min_kol + dif;

            vector<bool> array(amount + 1, false);
            array[0] = true;

            for (int i = 0; i < n; i++) {
                vector<bool> next = array;
                for (int s = 0; s <= amount; s++) {
                    if (array[s]) {
                        for (int k = min_kol; k <= min(maxK[i], max_kol); k++) {
                            if (s + k * nom[i] <= amount) {
                                next[s + k * nom[i]] = true;
                            }
                        }
                    }
                }
                array = next;
            }

            if (array[amount]) {
                
                vector<int> used(n, 0);
                int ost = amount;
                for (int i = n - 1; i >= 0; i--) {
                    for (int k = min(maxK[i], max_kol); k >= min_kol; k--) {
                        if (ost - k * nom[i] >= 0) {
                            used[i] = k;
                            ost -= k * nom[i];
                            break;
                        }
                    }
                }
                if (ost == 0) {
                    vector<Money> res;
                    for (int i = 0; i < n; i++) {
                        if (used[i] > 0) {
                            res.push_back({ nom[i], used[i] });
                        }
                    }
                    return res;
                }
            }
        }
    }
    return {};
}

int main() {
    
    ifstream file("input_1.json");
    if (!file.is_open()) {
        cout << "Ошибка: не найден input.json" << endl;
        return 1;
    }

    string text;
    string line;
    while (getline(file, line)) {
        text = text + line;
    }
    file.close();

    
    vector<vector<Money>> results;  
    int position = 0;

    while (true) {
        
        int start = text.find('{', position);
        if (start == -1) break;

       
        int end = text.find('}', start);
        string test = text.substr(start, end - start + 1);

        
        int p = test.find("amount");
        p = test.find(':', p);
        int num_start = p + 1;
        while (test[num_start] == ' ' || test[num_start] == '\n') num_start++;
        int numEnd = num_start;
        while (test[numEnd] >= '0' && test[numEnd] <= '9') numEnd++;
        int amount = stoi(test.substr(num_start, numEnd - num_start));

        p = test.find("strategy");
        p = test.find(':', p);
        int q1 = test.find('"', p + 1);
        int q2 = test.find('"', q1 + 1);
        string strategy = test.substr(q1 + 1, q2 - q1 - 1);

        
        p = test.find("wallet");
        int brStart = test.find('[', p);
        int brEnd = test.rfind(']');
        string walletStr = test.substr(brStart, brEnd - brStart + 1);

        vector<Money> wallet = Wallet(walletStr);
        vector<Money> result;

        if (strategy == "MAX") {
            result = MAX(wallet, amount);
        }
        else if (strategy == "MIN") {
            result = MIN(wallet, amount);
        }
        else if (strategy == "UNIFORM") {
            result = UNIFORM(wallet, amount);
        }
        results.push_back(result);
        position = end + 1;
    }

    ofstream out("output.json");

    out << "[\n";

    for (int t = 0; t < results.size(); t++) {
        out << "  {\n";
        out << "    \"dispense\": [";

        for (int i = 0; i < results[t].size(); i++) {
            out << "[" << results[t][i].nom << ", " << results[t][i].kol << "]";
            if (i != results[t].size() - 1) out << ", ";
        }

        out << "]\n";
        out << "  }";

        if (t != results.size() - 1) out << ",";
        out << "\n";
    }

    out << "]\n";
    out.close();

    return 0;
}

