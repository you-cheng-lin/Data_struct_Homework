#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;
class Polynomial; // 前置宣告 (forward declaration)

class Term {
    friend Polynomial; // 將 Polynomial 宣告為朋友類別（使其能存取 Term 的私有成員）
private:
    float coef;    // 係數 (coefficient)
    int exp;       // 指數 (exponent)
};

class Polynomial {
    // p(x) = a_0 * x^(e_0) + ... + a_n * x^(e_n)；由一組對應的有序對 <e_i, a_i> 所組成，
    // 其中 a_i 為非零的浮點數（float）係數，e_i 為非負的整數（integer）指數。
private:
    Term* termArray; // 非零項的陣列 (array of nonzero terms)
    int capacity;    // termArray 的總容量大小 (size of termArray)
    int terms;       // 非零項的實際個數 (number of nonzero terms)
public:
    Polynomial() :capacity(2), terms(0) {
        termArray = new Term[capacity];
    };
    // 建構子：建立一個值為 0 的多項式 p(x) = 0。

    // 複製建構子：深層複製，連陣列內容一起複製一份
    Polynomial(const Polynomial& p) :capacity(p.capacity), terms(p.terms) {
        termArray = new Term[capacity];
        copy(p.termArray, p.termArray + terms, termArray);
    }

    // 指定運算子：深層複製（先檢查是不是自己指定給自己）
    Polynomial& operator=(const Polynomial& p) {
        if (this == &p) return *this;
        delete[] termArray;
        capacity = p.capacity;
        terms = p.terms;
        termArray = new Term[capacity];
        copy(p.termArray, p.termArray + terms, termArray);
        return *this;
    }

    // 解構子：釋放動態配置的陣列
    ~Polynomial() {
        delete[] termArray;
    }

    Polynomial Add(Polynomial poly) {
        Polynomial c;
        int aPos = 0, bPos = 0;
        while (aPos < terms && bPos < poly.terms) {
            // 兩項的指數相同
            if (termArray[aPos].exp == poly.termArray[bPos].exp) {
                float t = termArray[aPos].coef
                    + poly.termArray[bPos].coef;
                // 係數不為零才加入結果
                if (t) c.newTerm(t, termArray[aPos].exp);
                aPos++; bPos++;
            }
            // 目前多項式的指數較小
            else if (termArray[aPos].exp < poly.termArray[bPos].exp) {
                c.newTerm(poly.termArray[bPos].coef,poly.termArray[bPos].exp);
                bPos++;
            }
            // 目前多項式的指數較大
            else {
                c.newTerm(termArray[aPos].coef,termArray[aPos].exp);
                aPos++;
            }
        }
        // 複製目前多項式剩餘的項目
        for (; aPos < terms; aPos++) {
            c.newTerm(termArray[aPos].coef,termArray[aPos].exp);
        }
        // 複製傳入多項式剩餘的項目
        for (; bPos < poly.terms; bPos++) {
            c.newTerm(poly.termArray[bPos].coef,poly.termArray[bPos].exp);
        }
        return c;
    }
    // 回傳目前多項式 (*this) 與 poly 相加後的和。

    Polynomial Mult(Polynomial poly) {
        Polynomial c; // 累積結果，初始為 0
        // 以目前多項式的每一項，分別乘上 poly 的所有項
        for (int i = 0; i < terms; i++) {
            Polynomial temp; // 存放「單一項 × poly」的乘積
            for (int j = 0; j < poly.terms; j++) {
                // 係數相乘、指數相加
                temp.newTerm(termArray[i].coef * poly.termArray[j].coef,
                             termArray[i].exp + poly.termArray[j].exp);
            }
            // 將部分乘積加入結果（Add 會自動合併相同指數的項）
            c = c.Add(temp);
        }
        return c;
    }
    // 回傳目前多項式 (*this) 與 poly 相乘後的積。

    void newTerm(const float theCoef, const int theExp) {
        if (theCoef == 0) return;
        if (terms == capacity) {
            capacity *= 2;
            Term* temp = new Term[capacity];
            copy(termArray, termArray + terms, temp);
            delete []termArray;
            termArray = temp;
        }
        termArray[terms].coef = theCoef;
        termArray[terms++].exp= theExp;
    }

    float Eval(float f) {
        float result = 0;
        // 逐項計算 coef * f^exp 並累加
        for (int i = 0; i < terms; i++) {
            result += termArray[i].coef * pow(f, termArray[i].exp);
        }
        return result;
    }
    // 將 f 代入目前多項式 (*this) 進行求值，並回傳計算結果。

    void Display() {
        // 多項式為 0 的情況
        if (terms == 0) {
            cout << "0" << endl;
            return;
        }
        for (int i = 0; i < terms; i++) {
            float c = termArray[i].coef;
            // 第一項直接輸出；其餘項依正負號補上 " + " 或 " - "
            if (i == 0) cout << c;
            else if (c > 0) cout << " + " << c;
            else cout << " - " << -c;
            // 指數為 0 時不印 x
            if (termArray[i].exp == 1) cout << "x";
            else if (termArray[i].exp != 0) cout << "x^" << termArray[i].exp;
        }
        cout << endl;
    }
    // 輸出目前多項式 (*this)。

    void Input() {
        // 先清空目前的多項式，重新輸入
        *this = Polynomial();

        int n;
        cout << "請輸入項數：";
        while (!(cin >> n) || n < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "項數必須是非負整數，請重新輸入：";
        }

        for (int i = 1; i <= n; i++) {
            float c;
            int e;
            cout << "第 " << i << " 項 - 係數：";
            while (!(cin >> c)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "係數必須是數字，請重新輸入：";
            }
            cout << "第 " << i << " 項 - 指數：";
            while (!(cin >> e) || e < 0) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "指數必須是非負整數，請重新輸入：";
            }
            // 把這一項包成「只有一項的多項式」，再用 Add 加進來。
            // Add 會自動排序（指數由大到小）、合併相同指數、並剔除係數為 0 的項，
            // 所以使用者不必按順序輸入。
            Polynomial single;
            single.newTerm(c, e);
            *this = Add(single);
        }
    }
    // 讓使用者輸入項數，以及每一項的係數與指數。
};


// 輸入 x，並輸出 p(x) 的值。name 是要顯示的名稱。
void DoEval(Polynomial& p, const char* name) {
    float x;
    cout << "請輸入 x 的值：";
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "x 必須是數字，請重新輸入：";
    }
    cout << name << "(" << x << ") = " << p.Eval(x) << endl;
}

// 加、乘算完之後，詢問是否要代入數字
void AskEval(Polynomial& p, const char* name) {
    char ans;
    cout << "是否要代入數字計算？(y/n)：";
    cin >> ans;
    if (ans == 'y' || ans == 'Y') DoEval(p, name);
}

int main(){
    Polynomial a, b; // 兩個多項式 A(x)、B(x)
    int choice;

    do {
        cout << "\n====== 多項式計算機 ======" << endl;
        cout << "1. 輸入多項式 A(x)" << endl;
        cout << "2. 輸入多項式 B(x)" << endl;
        cout << "3. 顯示多項式" << endl;
        cout << "4. 計算加法 A(x) + B(x)" << endl;
        cout << "5. 計算乘法 A(x) * B(x)" << endl;
        cout << "6. 代入數字計算" << endl;
        cout << "0. 離開" << endl;
        cout << "請選擇：";
        if (!(cin >> choice)) { // 輸入的不是數字
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        switch (choice) {
        case 1:
            a.Input();
            break;
        case 2:
            b.Input();
            break;
        case 3:
            cout << "A(x) = "; a.Display();
            cout << "B(x) = "; b.Display();
            break;
        case 4: {
            Polynomial sum = a.Add(b);
            cout << "A(x) + B(x) = "; sum.Display();
            AskEval(sum, "(A+B)");
            break;
        }
        case 5: {
            Polynomial prod = a.Mult(b);
            cout << "A(x) * B(x) = "; prod.Display();
            AskEval(prod, "(A*B)");
            break;
        }
        case 6: {
            int which;
            cout << "要代入哪一個多項式？(1: A(x)  2: B(x))：";
            if (!(cin >> which) || (which != 1 && which != 2)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "無效。" << endl;
                break;
            }
            if (which == 1) DoEval(a, "A");
            else            DoEval(b, "B");
            break;
        }
        case 0:
            cout << "程式結束。" << endl;
            break;
        default:
            cout << "無效，請重新選擇。" << endl;
        }
    } while (choice != 0);

    return 0;
}
