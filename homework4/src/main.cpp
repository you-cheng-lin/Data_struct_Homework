
#include <iostream>
using namespace std;

struct MatrixNode
{
    int row, col, value;
    MatrixNode* right;
    MatrixNode* down;

    MatrixNode(int r = 0, int c = 0, int v = 0)
    {
        row = r;
        col = c;
        value = v;
        right = this;
        down = this;
    }
};

// Available-space list
class NodePool
{
private:
    MatrixNode* available;

public:
    NodePool()
    {
        available = nullptr;
    }

    MatrixNode* GetNode(int r = 0, int c = 0, int v = 0)
    {
        MatrixNode* p;

        if (available == nullptr)
            p = new MatrixNode;
        else
        {
            p = available;
            available = available->right;
        }

        p->row = r;
        p->col = c;
        p->value = v;
        p->right = p;
        p->down = p;

        return p;
    }

    void ReturnNode(MatrixNode* p)
    {
        p->right = available;
        p->down = nullptr;
        available = p;
    }

    ~NodePool()
    {
        while (available != nullptr)
        {
            MatrixNode* p = available;
            available = available->right;
            delete p;
        }
    }
};

class Matrix
{
private:
    MatrixNode* head;
    MatrixNode* dimension;

    static NodePool& Pool()
    {
        static NodePool pool;
        return pool;
    }

    void Clear()
    {
        MatrixNode* current = head->right;

        while (current != head)
        {
            MatrixNode* next = current->right;
            Pool().ReturnNode(current);
            current = next;
        }

        head->right = head;
        head->down = head;
        dimension->value = 0;
    }

    // Insert a nonzero term while maintaining both sorted lists
    void Insert(int r, int c, int v)
    {
        if (v == 0)
            return;

        MatrixNode* rp = head;

        while (rp->right != head &&
               (rp->right->row < r ||
               (rp->right->row == r && rp->right->col < c)))
        {
            rp = rp->right;
        }

        // Check whether this position already exists
        if (rp->right != head &&
            rp->right->row == r &&
            rp->right->col == c)
        {
            rp->right->value += v;

            if (rp->right->value == 0)
                Remove(r, c);

            return;
        }

        MatrixNode* node = Pool().GetNode(r, c, v);

        // Insert into row list
        node->right = rp->right;
        rp->right = node;

        // Insert into column list
        MatrixNode* cp = head;

        while (cp->down != head &&
               (cp->down->col < c ||
               (cp->down->col == c && cp->down->row < r)))
        {
            cp = cp->down;
        }

        node->down = cp->down;
        cp->down = node;

        dimension->value++;
    }

    void Remove(int r, int c)
    {
        MatrixNode* rp = head;

        while (rp->right != head &&
               !(rp->right->row == r && rp->right->col == c))
        {
            rp = rp->right;
        }

        if (rp->right == head)
            return;

        MatrixNode* target = rp->right;

        // Remove from row list
        rp->right = target->right;

        // Remove from column list
        MatrixNode* cp = head;

        while (cp->down != head &&
               cp->down != target)
        {
            cp = cp->down;
        }

        if (cp->down == target)
            cp->down = target->down;

        Pool().ReturnNode(target);
        dimension->value--;
    }

    Matrix AddSub(const Matrix& b, int sign) const
    {
        if (dimension->row != b.dimension->row ||
            dimension->col != b.dimension->col)
        {
            cerr << "Matrix dimensions do not match.\n";
            return Matrix();
        }

        Matrix result(dimension->row, dimension->col);

        MatrixNode* pa = head->right;
        MatrixNode* pb = b.head->right;

        while (pa != head && pb != b.head)
        {
            if (pa->row < pb->row ||
               (pa->row == pb->row && pa->col < pb->col))
            {
                result.Insert(pa->row, pa->col, pa->value);
                pa = pa->right;
            }
            else if (pb->row < pa->row ||
                    (pb->row == pa->row && pb->col < pa->col))
            {
                result.Insert(pb->row, pb->col,
                              sign * pb->value);
                pb = pb->right;
            }
            else
            {
                result.Insert(pa->row, pa->col,
                              pa->value + sign * pb->value);

                pa = pa->right;
                pb = pb->right;
            }
        }

        while (pa != head)
        {
            result.Insert(pa->row, pa->col, pa->value);
            pa = pa->right;
        }

        while (pb != b.head)
        {
            result.Insert(pb->row, pb->col,
                          sign * pb->value);
            pb = pb->right;
        }

        return result;
    }

public:
    Matrix(int r = 0, int c = 0)
    {
        head = Pool().GetNode();
        dimension = Pool().GetNode(r, c, 0);

        head->right = head;
        head->down = head;
    }

    // Copy Constructor
    Matrix(const Matrix& a)
    {
        head = Pool().GetNode();
        dimension = Pool().GetNode(
            a.dimension->row,
            a.dimension->col,
            0
        );

        head->right = head;
        head->down = head;

        for (MatrixNode* p = a.head->right;
             p != a.head;
             p = p->right)
        {
            Insert(p->row, p->col, p->value);
        }
    }

    // Assignment Operator
    Matrix& operator=(const Matrix& a)
    {
        if (this == &a)
            return *this;

        Clear();

        dimension->row = a.dimension->row;
        dimension->col = a.dimension->col;

        for (MatrixNode* p = a.head->right;
             p != a.head;
             p = p->right)
        {
            Insert(p->row, p->col, p->value);
        }

        return *this;
    }

    // Destructor
    ~Matrix()
    {
        Clear();

        Pool().ReturnNode(head);
        Pool().ReturnNode(dimension);
    }

    // Input Operator
    friend istream& operator>>(istream& in, Matrix& m)
    {
        int r, c;

        cout << "Enter matrix dimensions (rows columns): ";

        if (!(in >> r >> c))
            return in;

        if (r < 0 || c < 0)
        {
            in.setstate(ios::failbit);
            return in;
        }

        m.Clear();

        m.dimension->row = r;
        m.dimension->col = c;

        cout << "Enter row col value (-1 -1 -1 to finish):\n";

        while (true)
        {
            int row, col, value;

            if (!(in >> row >> col >> value))
                return in;

            if (row == -1 && col == -1 && value == -1)
                break;

            if (row < 0 || row >= r ||
                col < 0 || col >= c)
            {
                cerr << "Invalid matrix position. Ignored.\n";
                continue;
            }

            m.Insert(row, col, value);
        }

        return in;
    }

    // Output Operator
    friend ostream& operator<<(ostream& out, const Matrix& m)
    {
        out << "Rows: " << m.dimension->row
            << ", Columns: " << m.dimension->col
            << ", Nonzero terms: " << m.dimension->value
            << '\n';

        for (MatrixNode* p = m.head->right;
             p != m.head;
             p = p->right)
        {
            out << p->row << " "
                << p->col << " "
                << p->value << '\n';
        }

        return out;
    }

    // Addition
    Matrix operator+(const Matrix& b) const
    {
        return AddSub(b, 1);
    }

    // Subtraction
    Matrix operator-(const Matrix& b) const
    {
        return AddSub(b, -1);
    }

    // Multiplication
    Matrix operator*(const Matrix& b) const
    {
        if (dimension->col != b.dimension->row)
        {
            cerr << "Matrix dimensions do not match for multiplication.\n";
            return Matrix();
        }

        Matrix result(dimension->row, b.dimension->col);

        MatrixNode* ar = head->right;

        while (ar != head)
        {
            int r = ar->row;

            MatrixNode* arEnd = ar;

            while (arEnd != head && arEnd->row == r)
                arEnd = arEnd->right;

            MatrixNode* bc = b.head->down;

            while (bc != b.head)
            {
                int c = bc->col;

                MatrixNode* bcEnd = bc;

                while (bcEnd != b.head && bcEnd->col == c)
                    bcEnd = bcEnd->down;

                int sum = 0;

                MatrixNode* pa = ar;
                MatrixNode* pb = bc;

                while (pa != arEnd && pb != bcEnd)
                {
                    if (pa->col < pb->row)
                        pa = pa->right;
                    else if (pa->col > pb->row)
                        pb = pb->down;
                    else
                    {
                        sum += pa->value * pb->value;

                        pa = pa->right;
                        pb = pb->down;
                    }
                }

                result.Insert(r, c, sum);

                bc = bcEnd;
            }

            ar = arEnd;
        }

        return result;
    }

    // Transpose
    Matrix Transpose() const
    {
        Matrix result(dimension->col, dimension->row);

        for (MatrixNode* p = head->right;
             p != head;
             p = p->right)
        {
            result.Insert(p->col, p->row, p->value);
        }

        return result;
    }
};

int main()
{
    Matrix A, B;

    cout << "========== Input Matrix A ==========\n";
    cin >> A;

    if (!cin)
    {
        cerr << "Invalid input.\n";
        return 1;
    }

    cout << "\n========== Input Matrix B ==========\n";
    cin >> B;

    if (!cin)
    {
        cerr << "Invalid input.\n";
        return 1;
    }

    cout << "\n========== Matrix A ==========\n";
    cout << A;

    cout << "\n========== Matrix B ==========\n";
    cout << B;

    cout << "\n========== A + B ==========\n";
    cout << A + B;

    cout << "\n========== A - B ==========\n";
    cout << A - B;

    cout << "\n========== A * B ==========\n";
    cout << A * B;

    cout << "\n========== Transpose of A ==========\n";
    cout << A.Transpose();

    Matrix C(A);
    Matrix D;

    D = B;

    cout << "\n========== Copy Constructor ==========\n";
    cout << C;

    cout << "\n========== Assignment Operator ==========\n";
    cout << D;

    return 0;
}
