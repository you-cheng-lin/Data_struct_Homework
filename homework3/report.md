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

假設多項式 A 有 n 個項目，多項式 B 有 m 個項目。

1. **Chain 走訪：** 每次需要從頭開始走訪節點，因此時間複雜度為 O(n)。
2. **多項式加法：** 先複製 A，再將 B 的項目逐一加入。由於每次加入項目都需要透過 NewTerm() 重新走訪串列，因此最壞情況約為 O(m(n+m))。
3. **多項式減法：** 和加法的方式相同，只是將 B 的係數改成負數後再加入，因此時間複雜度也是 O(m(n+m))。
4. **多項式乘法：** 使用兩層迴圈，將 A 和 B 的項目互相相乘，再透過 NewTerm() 合併相同指數。最壞情況約為 O(n²m²)。
5. **空間複雜度：** 原本多項式需要 O(n) 的空間，乘法結果最多會產生 nm 個項目，因此結果串列的空間最多為 O(nm)。

## 測試與驗證

### 測試資料

輸入多項式 A：

```text
3
3 2
2 1
1 0
```

代表：

A(x) = 3x² + 2x + 1

輸入多項式 B：

```text
2
4 1
5 0
```

代表：

B(x) = 4x + 5

### 測試結果

**1. 加法**

```text
A + B = 3x^2+6x+6
```

將相同指數的係數相加，得到 3x² + 6x + 6。

**2. 減法**

```text
A - B = 3x^2-2x-4
```

將 B 的係數變成負數後，再與 A 相加。

**3. 乘法**

```text
A * B = 12x^3+23x^2+14x+5
```

將兩個多項式的項目互相相乘，再將相同指數的項目合併。

**4. 代入計算**

輸入 x = 2：

```text
A(2) = 17
B(2) = 13
```

計算結果與原本多項式代入 x = 2 的結果相同。

## 申論及開發報告

這次作業和之前使用陣列的方式不太一樣，這次需要自己建立節點，再利用節點之間的連結來儲存多項式。

一開始比較需要注意的是循環鏈結串列的結構，因為最後一個節點不是指向 NULL，而是指回 Header。如果走訪時沒有正確判斷 End()，就可能一直循環下去。

另外，這次也有使用 Iterator，讓 Polynomial 在處理資料時不需要直接操作節點的 link，使用起來比較方便。

在多項式運算的部分，我使用 NewTerm() 來處理相同指數的合併，這樣加法、減法和乘法都可以使用相同的方式處理。

做完這次作業後，對 Template、Iterator 和 Circular Linked List 的使用有比較清楚的了解，也比較知道如何把不同的類別組合起來完成一個程式。
