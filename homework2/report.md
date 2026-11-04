# 41443120

# 作業二：多項式的實作
## 解題說明

### 多項式的實作
原題目要求把多項式的儲存方式及加法、乘法、代入數字的實作完成

如下我們可以看到，原題目已經將多項式的儲存宣告提供給我們了

```cpp
  class Term {
		friend Polynomial; // 將 Polynomial 宣告為朋友類別（使其能存取 Term 的私有成員）
	private:
		float coef;    // 係數 (coefficient)
		int exp;       // 指數 (exponent)
	};

	private:
		Term* termArray; // 非零項的陣列 (array of nonzero terms)
		int capacity;    // termArray 的總容量大小 (size of termArray)
		int terms;       // 非零項的實際個數 (number of nonzero terms)

```

 **而我們需要做的是**

  #### 儲存方式的設計

  多項式只存「**係數不為零的項**」，並且**依指數由大到小**存放在 `termArray` 裡。

  例如 `3x^3 + 2x + 1` 在陣列中的樣子是：

| 位置 | 0 | 1 | 2 |
| :--: | :--: | :--: | :--: |
| coef | 3 | 2 | 1 |
| exp  | 3 | 1 | 0 |

 #### 動態擴增及新增一項

  `newTerm` 負責把一項放進陣列最後面：

    係數為 0 的項直接不存
  	陣列滿了（terms == capacity）就把容量加倍，再把舊資料搬到新陣列
    因為只會放在最後面，所以呼叫時必須照指數由大到小的順序

#### 加法

  因為兩個多項式都已經由大到小排好，所以用「雙指標合併」的方式，
  `aPos`、`bPos` 分別指向兩個多項式目前比較的項，每次比較指數：

  - **指數相同**：係數相加，結果不為 0 才加入，兩個指標都往後移
  - **其中一個指數較大**：把較大的那一項放進結果，該指標往後移
  - **其中一邊先用完**：把另一邊剩下的項全部複製進結果

  每次都先放指數較大的，所以結果也會維持由大到小的順序。

  #### 乘法

  乘法的概念就是分配律：A 的每一項乘上 B 的每一項，
  係數相乘、指數相加，最後再把同類項合併。

  做法是：

  1. 取出 A 的第 i 項，乘上 B 的所有項，得到一個暫時的多項式 `temp`
     （因為 B 本來就由大到小，乘上同一項之後順序不變，所以 `temp` 也是排好的）
  2. 用 `Add` 把 `temp` 加進結果 `c`，`Add` 會自動合併相同指數的項

  #### 代入數字

  把 x 換成給定的數字，每一項計算 `coef * f^exp`，再全部加總。

  #### 輸入多項式

  讓使用者輸入項數 n，再輸入每一項的係數與指數。

  為了讓使用者**不必照順序輸入**，每輸入一項，就把它包成只有一項的多項式 `single`，
  再用 `Add` 加進目前的多項式。`Add` 會自動做到：

  - 依指數由大到小排序
  - 合併相同指數的項
  - 去掉係數為 0 的項

  另外也檢查輸入的合法性：項數與指數不可以是負數，係數必須是數字，輸入錯誤會要求重新輸入。

  #### 選單

  深碗課程額外實作。

  在 `main` 裡用 `do...while` 搭配 `switch` 做出選單，直到使用者選 0 才結束：

| 選項 | 功能 |
| :--: | :-- |
| 1 | 輸入多項式 A(x) |
| 2 | 輸入多項式 B(x) |
| 3 | 顯示多項式 |
| 4 | 計算加法 A(x) + B(x) |
| 5 | 計算乘法 A(x) * B(x) |
| 6 | 代入數字計算 |
| 0 | 離開 |

## 程式實作
```cpp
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
```
## 效能分析

讓 m、n 分別為 A(x)、B(x) 的項數（非零項的個數），k 為 `Input` 輸入的項數。

### 時間複雜度

| 函式 | 時間複雜度 | 說明 |
| :-- | :--: | :-- |
| `newTerm` | O(1)（均攤） | 容量滿了才擴增，偶爾一次 O(terms) |
| `Add` | O(m + n) | 雙指標各走一遍，每項只處理一次 |
| `Mult` | O(m²n)（最壞） | 見下方推導 |
| `Eval` | O(n) | 每一項算一次 `coef * pow(f, exp)`（`pow` 視為 O(1)） |
| `Display` | O(n) | 每一項輸出一次 |
| `Input` | O(k²) | 每輸入一項就做一次 `Add`，見下方推導 |

**newTerm**
因為容量滿了才加倍，所以擴增時搬動的資料量是 2 + 4 + 8 + … ≤ 2n，
分攤到 n 次新增，每次平均只多花常數時間。

**Add**
兩個指標 `aPos`、`bPos` 只會往後移、不會回頭，每一輪迴圈至少有一個指標前進，
所以最多執行 m + n 輪，再加上複製剩餘項目，總共仍是 O(m + n)。

**Mult**
外層迴圈跑 m 次，第 i 次做兩件事：

1. 建立 `temp`：A 的一項乘 B 的 n 項，O(n)
2. `c = c.Add(temp)`：此時 c 最多有 (i − 1)·n 項，`Add` 與指定複製都是 O(i·n)

總和 n·(1 + 2 + … + m) = n·m(m+1)/2，也就是 O(m²n)。
最壞情況是所有乘積的指數都不同、沒有任何同類項可以合併，c 會一路長到 m·n 項。
當 m = n 時為 O(n³)。

**Input**
第 j 項輸入時，目前多項式已有 j − 1 項，`Add` 與複製需要 O(j)，
加總 1 + 2 + … + k 得 O(k²)。

### 空間複雜度

| 項目 | 空間複雜度 | 說明 |
| :-- | :--: | :-- |
| 一個多項式 | O(n) | 只存非零項，且容量不會超過項數的 2 倍 |
| `Add` | O(m + n) | 結果最多 m + n 項，另有傳值複製的 O(n) |
| `Mult` | O(m·n)（最壞） | 結果最多 m·n 項，`temp` 為 O(n) |
| `Eval`、`Display` | O(1) | 只用到幾個變數 |
| `Input` | O(k) | 多項式本身的大小 |


## 測試與驗證

本次測試主要驗證多項式計算機的輸入、顯示、加法、乘法、數值代入及程式結束等功能是否正常運作。

### 1. 測試資料

| 多項式 | 輸入項數 | 係數與指數 | 預期多項式 |
|---|---:|---|---|
| A(x) | 3 | (1, 0)、(2, 1)、(3, 3) | \(3x^3+2x+1\) |
| B(x) | 3 | (4, 0)、(-2, 1)、(1, 2) | \(x^2-2x+4\) |

### 2. 功能測試結果

| 測試項目 | 測試輸入 | 預期結果 | 實際結果 | 測試結果 |
|---|---|---|---|---|
| 多項式 A 輸入 | 3 項：1、2、3 | 成功建立 A(x) | 成功建立 A(x) | 通過 |
| 多項式 B 輸入 | 3 項：4、-2、1 | 成功建立 B(x) | 成功建立 B(x) | 通過 |
| 多項式顯示 | 選擇功能 3 | 顯示兩個多項式 | A(x) = 3x³ + 2x + 1；B(x) = x² - 2x + 4 | 通過 |
| 多項式加法 | A(x) + B(x) | \(3x^3+x^2+5\) | \(3x^3+1x^2+5\) | 通過 |
| 加法代入計算 | x = 2 | 33 | 33 | 通過 |
| 多項式乘法 | A(x) * B(x) | \(3x^5-6x^4+14x^3-3x^2+6x+4\) | \(3x^5-6x^4+14x^3-3x^2+6x+4\) | 通過 |
| 乘法代入計算 | x = 2 | 116 | 116 | 通過 |
| A(x) 代入計算 | x = 2 | 29 | 29 | 通過 |
| B(x) 代入計算 | x = 2 | 4 | 4 | 通過 |
| 程式結束 | 選擇功能 0 | 正常結束程式 | 顯示「程式結束。」 | 通過 |




## 申論及開發報告

### 開發過程遇到的問題

**淺層複製問題。**
`Add` 和 `Mult` 是用傳值的，每次呼叫都會複製一份 `Polynomial`。
但 `Polynomial` 裡面有用 `new` 配出來的陣列，預設的複製只會複製「指標」，
結果兩個物件會共用同一塊陣列。這時候如果有寫解構子，離開函式時同一塊記憶體會被釋放兩次，程式就會當機；
如果不寫解構子，雖然不會當機，但記憶體會一直漏掉。
AI 告訴我這是 C++ 有名的 Rule of Three：只要類別需要自己的解構子，
通常也要自己寫複製建構子和 `operator=`。照著補上這三個之後，每個物件都有自己獨立的陣列，問題就解決了。

**排序是 `Add` 的前提，輸入不能直接 `newTerm`。**
`newTerm` 只會把項目放到最後面，不會幫忙排序。如果使用者亂序輸入，`Add` 就會算錯。
所以輸入的時候，不能直接用 `newTerm`，而是把每一項包成只有一項的多項式，
再用 `Add` 加進去，讓 `Add` 順便幫忙排序、合併同類項。

### 限制與可改進之處

1. **乘法的效率不夠好。**
   目前是 O(m²n)，因為每乘完一項就要呼叫一次 `Add`，而結果會越來越長。
   比較好的做法是先把 m·n 個乘積全部收集起來，排序後一次合併同類項，時間可以降到 O(mn log(mn))。
   這次選擇重複利用 `Add`，是因為寫起來比較簡單，也不容易寫錯。

2. **傳值可以改成傳參考。**
   `Add(Polynomial poly)` 每次都會多複製一份，改成 `const Polynomial&` 就可以省下複製的時間與空間。
   這裡保留傳值，是為了維持原題目給的函式寫法。

3. **係數是 1 的時候顯示不太自然。**
   現在會印成 `1x^2`，但數學上通常寫成 `x^2`。可以在 `Display` 裡特別處理係數為 ±1 的情況。

### 心得

之前就很好奇電腦怎麼算多項式的，透過這次實作才知道，原來是將多項式拆解成一個個項目，分別儲存係數與指數，再透過陣列進行運算。像是加法可以透過比較指數，找出相同的項目並合併係數，而乘法則是將每一項分別相乘，再將相同指數的項目合併。

另外，這次遇到指標指向相同記憶體位置的問題也讓我覺得很有趣。原本以為直接複製物件就能完成資料複製，但如果只是複製指標，兩個物件就會指向同一個陣列，這樣就會造成資料互相影響。這也讓我進一步認識到淺層複製與深層複製的差異，以及複製建構子、指定運算子和解構子的用途。

