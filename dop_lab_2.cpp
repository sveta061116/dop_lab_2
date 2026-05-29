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

vector<Money> Wallet(string str) {
    vector<Money> money_res;
    if (str.empty()) return money_res;

    int position = 0;
    while (true) {
        int start = str.find('[', position);
        if (start == -1) break;
        int end = str.find(']', start);
        if (end == -1) break;

        string data = str.substr(start + 1, end - start - 1);
        int comma = data.find(',');
        if (comma == -1) break;

        try {
            int nom = stoi(data.substr(0, comma));
            int cnt = stoi(data.substr(comma + 1));
            money_res.push_back({ nom, cnt });
        }
        catch (...) {
            break;
        }
        position = end + 1;
    }

    if (money_res.size() <= 1) return money_res;

    for (int i = 0; i < (int)money_res.size() - 1; i++) {
        for (int j = i + 1; j < (int)money_res.size(); j++) {
            if (money_res[i].nom > money_res[j].nom) {
                swap(money_res[i], money_res[j]);
            }
        }
    }
    return money_res;
}

vector<Money> MAX(vector<Money>& wallet, int amount) {
    vector<Money> res;
    if (amount <= 0) return res;

    int ost = amount;
    for (int i = (int)wallet.size() - 1; i >= 0; i--) {
        if (wallet[i].nom <= 0) continue;
        int use = min(wallet[i].kol, ost / wallet[i].nom);
        if (use > 0) {
            res.push_back({ wallet[i].nom, use });
            ost -= use * wallet[i].nom;
        }
    }
    if (ost != 0) return {};

    for (int i = 0; i < (int)res.size() / 2; i++) {
        swap(res[i], res[res.size() - 1 - i]);
    }
    return res;
}

vector<Money> MIN(vector<Money>& wallet, int amount) {
    vector<Money> res;
    if (amount <= 0) return res;

    int ost = amount;
    for (int i = 0; i < (int)wallet.size(); i++) {
        if (wallet[i].nom <= 0) continue;
        int use = min(wallet[i].kol, ost / wallet[i].nom);
        if (use > 0) {
            res.push_back({ wallet[i].nom, use });
            ost -= use * wallet[i].nom;
        }
    }
    if (ost != 0) return {};
    return res;
}

vector<Money> UNIFORM(vector<Money>& wallet, int amount) {
    vector<Money> res;
    if (amount <= 0 || wallet.empty()) return res;

    int n = (int)wallet.size();
    vector<int> nom(n), maxK(n);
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
                        int maxPossible = min(maxK[i], max_kol);
                        for (int k = min_kol; k <= maxPossible; k++) {
                            long long sum = (long long)s + (long long)k * nom[i];
                            if (sum <= amount) {
                                next[(int)sum] = true;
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
                    int maxPossible = min(maxK[i], max_kol);
                    for (int k = maxPossible; k >= min_kol; k--) {
                        if (ost - k * nom[i] >= 0) {
                            used[i] = k;
                            ost -= k * nom[i];
                            break;
                        }
                    }
                }
                if (ost == 0) {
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
    try {
        ifstream file("input_1.json");
        if (!file.is_open()) {
            cout << "Ошибка: не найден input_1.json" << endl;
            cout << "Проверьте, что файл лежит в папке с программой" << endl;
            return 1;
        }

        string text;
        string line;
        while (getline(file, line)) {
            text = text + line;
        }
        file.close();

        if (text.empty()) {
            cout << "Ошибка: файл input.json пуст" << endl;
            return 1;
        }

        vector<vector<Money>> results;
        int position = 0;

        while (true) {
            int start = text.find('{', position);
            if (start == -1) break;

            int end = text.find('}', start);
            if (end == -1) break;

            string test = text.substr(start, end - start + 1);

            // Поиск amount
            int p = (int)test.find("amount");
            if (p == -1) { position = end + 1; continue; }
            p = (int)test.find(':', p);
            if (p == -1) { position = end + 1; continue; }

            int num_start = p + 1;
            while (num_start < (int)test.length() && (test[num_start] == ' ' || test[num_start] == '\n')) num_start++;
            int numEnd = num_start;
            while (numEnd < (int)test.length() && test[numEnd] >= '0' && test[numEnd] <= '9') numEnd++;

            if (num_start == numEnd) { position = end + 1; continue; }

            int amount = stoi(test.substr(num_start, numEnd - num_start));

            // Поиск strategy
            p = (int)test.find("strategy");
            if (p == -1) { position = end + 1; continue; }
            p = (int)test.find(':', p);
            if (p == -1) { position = end + 1; continue; }

            int q1 = (int)test.find('"', p + 1);
            if (q1 == -1) { position = end + 1; continue; }
            int q2 = (int)test.find('"', q1 + 1);
            if (q2 == -1) { position = end + 1; continue; }

            string strategy = test.substr(q1 + 1, q2 - q1 - 1);

            // Поиск wallet
            p = (int)test.find("wallet");
            if (p == -1) { position = end + 1; continue; }

            int brStart = (int)test.find('[', p);
            if (brStart == -1) { position = end + 1; continue; }
            int brEnd = (int)test.rfind(']');
            if (brEnd == -1) { position = end + 1; continue; }

            string walletStr = test.substr(brStart, brEnd - brStart + 1);

            // ИСПРАВЛЕНО: вызов функции Wallet (с большой буквы)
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
        if (!out.is_open()) {
            cout << "Ошибка: не удалось создать output.json" << endl;
            return 1;
        }

        out << "[\n";
        for (int t = 0; t < (int)results.size(); t++) {
            out << "  {\n";
            out << "    \"dispense\": [";
            for (int i = 0; i < (int)results[t].size(); i++) {
                out << "[" << results[t][i].nom << ", " << results[t][i].kol << "]";
                if (i != (int)results[t].size() - 1) out << ", ";
            }
            out << "]\n";
            out << "  }";
            if (t != (int)results.size() - 1) out << ",";
            out << "\n";
        }
        out << "]\n";
        out.close();

        cout << "Создан файл " << endl;
       

    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }
    catch (...) {
        cout << "ошибка" << endl;
        return 1;
    }

    return 0;
}