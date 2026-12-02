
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
