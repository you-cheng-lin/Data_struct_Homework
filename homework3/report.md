# 41443120

# 作業三：多項式環狀鏈結串列

## 解題說明

### 問題描述

這次作業主要是使用 Template 和 Circular Linked List 來實作多項式。題目要求使用 ChainNode、Chain 和 ChainIterator 建立循環鏈結串列，並利用這個結構來儲存多項式。

除了儲存資料以外，還需要完成多項式的輸入、輸出、複製、指定、加法、減法、乘法以及代入數字計算。

### 解題策略

這次我先將程式分成幾個部分來完成。

**ChainNode：** 用來建立節點，每個節點包含資料和下一個節點的位置。
**Chain：** 負責管理節點，使用 Header Node 建立循環鏈結串列。
**ChainIterator：** 用來走訪鏈結串列，透過 Begin() 和 End() 判斷走訪的位置。
**Polynomial：** 使用 Chain 儲存多項式，每個節點存放係數和指數。

在多項式運算的部分，使用 NewTerm() 來新增項目。新增時會先檢查指數是否相同，如果相同就將係數相加，如果係數最後變成 0，就不再保留該項目。

這樣在進行加法、減法和乘法時，就不需要另外處理重複的指數。

## 程式實作

```c++
#include <iostream>
#include <cmath>
using namespace std;

template<class T>
class ChainNode
{
public:
    T data;
    ChainNode<T>* link;

    ChainNode(T data = T())
    {
        this->data = data;
        link = 0;
    }
};

template<class T>
class ChainIterator
{
private:
    ChainNode<T>* current;

public:
    ChainIterator(ChainNode<T>* p = 0)
    {
        current = p;
    }

    T& operator*()
    {
        return current->data;
    }

    ChainIterator<T>& operator++()
    {
        current = current->link;
        return *this;
    }

    bool operator!=(const ChainIterator<T>& x) const
    {
        return current != x.current;
    }
};

template<class T>
class Chain
{
private:
    ChainNode<T>* header;
    ChainNode<T>* tail;

    static ChainNode<T>* available;

    ChainNode<T>* GetNode(const T& data)
    {
        ChainNode<T>* p;

        if (available != 0)
        {
            p = available;
            available = available->link;
            p->data = data;
        }
        else
        {
            p = new ChainNode<T>(data);
        }

        return p;
    }

    void RetNode(ChainNode<T>* p)
    {
        p->link = available;
        available = p;
    }

public:
    typedef ChainIterator<T> iterator;

    Chain()
    {
        if (available != 0)
        {
            header = available;
            available = available->link;
        }
        else
        {
            header = new ChainNode<T>;
        }

        header->link = header;
        tail = header;
    }

    Chain(const Chain<T>& x)
    {
        if (available != 0)
        {
            header = available;
            available = available->link;
        }
        else
        {
            header = new ChainNode<T>;
        }

        header->link = header;
        tail = header;

        for (iterator it = x.Begin(); it != x.End(); ++it)
        {
            InsertBack(*it);
        }
    }

    ~Chain()
    {
        Clear();
        RetNode(header);
    }

    Chain<T>& operator=(const Chain<T>& x)
    {
        if (this != &x)
        {
            Clear();

            for (iterator it = x.Begin(); it != x.End(); ++it)
            {
                InsertBack(*it);
            }
        }

        return *this;
    }

    iterator Begin() const
    {
        return iterator(header->link);
    }

    iterator End() const
    {
        return iterator(header);
    }

    void InsertBack(const T& data)
    {
        ChainNode<T>* newNode = GetNode(data);

        newNode->link = header;
        tail->link = newNode;
        tail = newNode;
    }

    void Clear()
    {
        ChainNode<T>* current = header->link;

        while (current != header)
        {
            ChainNode<T>* next = current->link;

            RetNode(current);

            current = next;
        }

        header->link = header;
        tail = header;
    }
};

template<class T>
ChainNode<T>* Chain<T>::available = 0;

template<class T>
struct Term
{
    T coef;
    int exp;

    Term(T coef = 0, int exp = 0)
    {
        this->coef = coef;
        this->exp = exp;
    }
};


template<class T>
class Polynomial
{
private:
    Chain<Term<T>> terms;

    void NewTerm(T coef, int exp)
    {
        if (coef == 0)
            return;

        Chain<Term<T>> result;
        bool found = false;

        for (typename Chain<Term<T>>::iterator it = terms.Begin();
             it != terms.End(); ++it)
        {
            if (!found && exp > (*it).exp)
            {
                result.InsertBack(Term<T>(coef, exp));
                found = true;
            }

            if ((*it).exp == exp)
            {
                coef += (*it).coef;

                if (coef != 0)
                    result.InsertBack(Term<T>(coef, exp));

                found = true;
            }
            else
            {
                result.InsertBack(*it);
            }
        }

        if (!found)
            result.InsertBack(Term<T>(coef, exp));

        terms = result;
    }

public:

    Polynomial()
    {
    }

    Polynomial(const Polynomial<T>& x)
    {
        terms = x.terms;
    }

    const Polynomial<T>& operator=(const Polynomial<T>& x)
    {
        if (this != &x)
            terms = x.terms;

        return *this;
    }

    template<class U>
    friend istream& operator>>(istream& in, Polynomial<U>& x);

    template<class U>
    friend ostream& operator<<(ostream& out, const Polynomial<U>& x);


    // Addition

    Polynomial<T> operator+(const Polynomial<T>& b) const
    {
        Polynomial<T> result(*this);

        for (typename Chain<Term<T>>::iterator it = b.terms.Begin();
             it != b.terms.End(); ++it)
        {
            result.NewTerm((*it).coef, (*it).exp);
        }

        return result;
    }


    // Subtraction

    Polynomial<T> operator-(const Polynomial<T>& b) const
    {
        Polynomial<T> result(*this);

        for (typename Chain<Term<T>>::iterator it = b.terms.Begin();
             it != b.terms.End(); ++it)
        {
            result.NewTerm(-(*it).coef, (*it).exp);
        }

        return result;
    }


    // Multiplication

    Polynomial<T> operator*(const Polynomial<T>& b) const
    {
        Polynomial<T> result;

        for (typename Chain<Term<T>>::iterator i = terms.Begin();
             i != terms.End(); ++i)
        {
            for (typename Chain<Term<T>>::iterator j = b.terms.Begin();
                 j != b.terms.End(); ++j)
            {
                result.NewTerm(
                    (*i).coef * (*j).coef,
                    (*i).exp + (*j).exp
                );
            }
        }

        return result;
    }


    // Evaluate

    float Evaluate(float x) const
    {
        float result = 0;

        for (typename Chain<Term<T>>::iterator it = terms.Begin();
             it != terms.End(); ++it)
        {
            result += (*it).coef * pow(x, (*it).exp);
        }

        return result;
    }
};

template<class T>
istream& operator>>(istream& in, Polynomial<T>& x)
{
    int n;

    in >> n;

    if (!in || n < 0)
    {
        in.setstate(ios::failbit);
        return in;
    }

    x.terms.Clear();

    for (int i = 0; i < n; i++)
    {
        T coef;
        int exp;

        in >> coef >> exp;

        if (!in)
            return in;

        x.NewTerm(coef, exp);
    }

    return in;
}

template<class T>
ostream& operator<<(ostream& out, const Polynomial<T>& x)
{
    bool first = true;

    for (typename Chain<Term<T>>::iterator it = x.terms.Begin();
         it != x.terms.End(); ++it)
    {
        if (!first && (*it).coef > 0)
            out << "+";

        out << (*it).coef;

        if ((*it).exp == 1)
            out << "x";
        else if ((*it).exp != 0)
            out << "x^" << (*it).exp;

        first = false;
    }

    if (first)
        out << "0";

    return out;
}

int main()
{
    Polynomial<int> a, b;
    float x;
    int choice;

    cout << "Enter Polynomial A (n, coef, exp): ";
    cin >> a;

    cout << "Enter Polynomial B (n, coef, exp): ";
    cin >> b;

    if (!cin)
    {
        cout << "Invalid input!" << endl;
        return 1;
    }

    while (true)
    {
        cout << "\n========== Polynomial ==========" << endl;
        cout << "1. Addition A + B" << endl;
        cout << "2. Subtraction A - B" << endl;
        cout << "3. Multiplication A * B" << endl;
        cout << "4. Evaluate A(x)" << endl;
        cout << "5. Evaluate B(x)" << endl;
        cout << "6. Display A and B" << endl;
        cout << "7. Re-enter A and B" << endl;
        cout << "0. Exit" << endl;

        cout << "Choose: ";
        cin >> choice;

        if (!cin)
            break;

        switch (choice)
        {
        case 1:
            cout << "A + B = " << a + b << endl;
            break;

        case 2:
            cout << "A - B = " << a - b << endl;
            break;

        case 3:
            cout << "A * B = " << a * b << endl;
            break;

        case 4:
            cout << "Enter x: ";
            cin >> x;
            cout << "A(" << x << ") = "
                 << a.Evaluate(x) << endl;
            break;

        case 5:
            cout << "Enter x: ";
            cin >> x;
            cout << "B(" << x << ") = "
                 << b.Evaluate(x) << endl;
            break;

        case 6:
            cout << "A(x) = " << a << endl;
            cout << "B(x) = " << b << endl;
            break;

        case 7:
            cout << "Enter Polynomial A: ";
            cin >> a;

            cout << "Enter Polynomial B: ";
            cin >> b;

            if (!cin)
            {
                cout << "Invalid input!" << endl;
                return 1;
            }
            break;

        case 0:
            cout << "Program terminated." << endl;
            return 0;

        default:
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}
```

## 效能分析

| 函式 | 時間複雜度 | 說明 |
| :-- | :--: | :-- |
| `NewTerm` | O(n) | 每次新增需從頭走訪串列，檢查是否有相同指數的項 |
| 加法（`+`） | O(m(n + m))（最壞） | 複製 A 後，B 的 $m$ 項逐一呼叫 `NewTerm`，見下方推導 |
| 減法（`-`） | O(m(n + m))（最壞） | 邏輯同加法，將 B 的係數變號後逐一加入，見下方推導 |
| 乘法（`*`） | O(n²m²)（最壞） | 產生 $nm$ 個乘積項，每次皆呼叫 `NewTerm`，見下方推導 |
| 代入計算 | O(n) | 透過 Iterator 走訪每一項並計算 `coef * pow(x, exp)` |
| 輸出 / 顯示 | O(n) | 透過 Iterator 走訪每一項並依序輸出 |
| 輸入多項式 | O(k²) | 每輸入一項就做一次 `NewTerm`，見下方推導 |

**`NewTerm`**
因為環狀鏈結串列無法像陣列一樣直接用索引跳躍存取，每次新增項目時，都必須透過 `ChainIterator` 從 `Begin()` 開始往後找，檢查串列中是否已經存在相同指數的節點，因此走訪一輪的時間複雜度為 O(n)。

**加法與減法**
加法會先複製多項式 A（花費 O(n)），接著走訪多項式 B 的 $m$ 個項目，逐一透過 `NewTerm` 加入結果串列中。第 $i$ 次加入時，結果串列最多已有 $n + i - 1$ 個節點，從頭走訪需要 O(n + i)。
加總 $(n + 1) + (n + 2) + \dots + (n + m) = mn + \frac{m(m+1)}{2}$，最壞情況下的時間複雜度為 O(m(n + m))。
減法則是將 B 的每一項係數改為負數後再呼叫 `NewTerm`，流程完全相同，因此複雜度同樣是 O(m(n + m))。

**乘法**
外層迴圈走訪 A 的 $n$ 項，內層迴圈走訪 B 的 $m$ 項，總共會產生 $n \cdot m$ 個乘積項。
最壞情況是所有乘積的指數都不同、沒有任何同類項可以合併，結果串列會一路長到 $nm$ 個節點。第 $j$ 次呼叫 `NewTerm` 時，需要走訪目前已累積的 $j - 1$ 個節點，
加總 $1 + 2 + \dots + nm = \frac{nm(nm+1)}{2}$，因此最壞情況下的時間複雜度為 O(n²m²)。當 $m = n$ 時為 O(n⁴)。

**輸入多項式**
第 $j$ 項輸入時，目前多項式已有 $j - 1$ 個節點，呼叫 `NewTerm` 走訪並插入需要 O(j)，
加總 $1 + 2 + \dots + k = \frac{k(k+1)}{2}$，得時間複雜度為 O(k²)。

### 空間複雜度

| 項目 | 空間複雜度 | 說明 |
| :-- | :--: | :-- |
| 一個多項式 | O(n) | 只存非零項（每個節點 1 個 `ChainNode`），外加 1 個 Header Node |
| 加法 / 減法 | O(n + m) | 結果串列最多包含 $n + m$ 個節點 |
| 乘法 | O(nm)（最壞） | 若乘積項指數皆不相同，結果最多會產生 $nm$ 個節點 |
| 代入計算、輸出 | O(1) | 只用到 `ChainIterator` 與少數幾個區域變數 |
| 輸入多項式 | O(k) | 多項式本身動態配置的節點空間 |

## 測試與驗證

### 測試資料

| 多項式 | 輸入項數 | 輸入資料（係數 指數） | 代表多項式 |
| :--: | :--: | :-- | :-- |
| A(x) | 3 | `3 2`、`2 1`、`1 0` | $3x^2 + 2x + 1$ |
| B(x) | 2 | `4 1`、`5 0` | $4x + 5$ |

### 測試結果

| 測試項目 | 測試輸入 | 預期結果 | 實際結果 | 測試結果 |
| :-- | :-- | :-- | :-- | :--: |
| 多項式加法 | `A + B` | $3x^2 + 6x + 6$ | `3x^2+6x+6` | 通過 |
| 多項式減法 | `A - B` | $3x^2 - 2x - 4$ | `3x^2-2x-4` | 通過 |
| 多項式乘法 | `A * B` | $12x^3 + 23x^2 + 14x + 5$ | `12x^3+23x^2+14x+5` | 通過 |
| A(x) 代入計算 | $x = 2$ | $3(4) + 2(2) + 1 = 17$ | `A(2) = 17` | 通過 |
| B(x) 代入計算 | $x = 2$ | $4(2) + 5 = 13$ | `B(2) = 13` | 通過 |

## 申論及開發報告

### 限制與可改進之處

1. **乘法的效率不夠好。**
   目前乘法最壞情況是 $O(n^2m^2)$，因為每產生一項乘積就要呼叫一次 `NewTerm()`，而結果串列會一路變長、每次都要重新走訪。
   比較好的做法是先把 $nm$ 個乘積項收集起來或先排序再一次合併，時間可以降得更低。
   這次選擇全部交給 `NewTerm()` 處理，是因為寫起來比較單純，也比較不容易寫錯。

2. **加、減法每次都重新走訪串列。**
   目前加法與減法都是先複製一份 A，再把 B 的每一項逐一丟進 `NewTerm()`，最壞情況是 $O(m(n+m))$。
   如果能搭配排序或直接依指數順序插入，可以減少重複走訪的次數，不過現階段以正確性與程式可讀性為優先。

3. **動態節點的記憶體管理需要更嚴謹。**
   環狀鏈結串列的節點都是動態配置出來的，複製、指定與解構時都必須確保節點能正確複製與釋放，避免記憶體洩漏或重複釋放的問題。

### 心得

之前上課一直搞不懂鏈結串列怎麼拿來搭配多項式的，透過這次實作才知道，原來是把每個非零項包成節點並串成環狀結構。像是加法可以把 B 的項目逐一加入並合併同類項，減法則是把 B 的係數改成負數後再用相同方式處理，而乘法就是把兩邊的項目兩兩相乘再合併。

另外，這次遇到環狀指標容易繞不出來、以及不同類別之間如何分工的問題也讓我覺得很有趣。原本以為只要把節點串起來就能算，但實際做過之後才更體會到 `ChainNode`、`Chain`、`ChainIterator` 與 `Polynomial` 各自負責什麼角色，也對 Template、Iterator 與 Circular Linked List 的搭配使用有更清楚的認識。
