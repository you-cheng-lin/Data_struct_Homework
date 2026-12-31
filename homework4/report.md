# 41443120

# 作業四：稀疏矩陣鏈結串列實作

## 解題說明

### 問題描述

稀疏矩陣的特點是矩陣中大部分元素都是零，因此不需要儲存所有元素，只需要記錄非零項目的列、欄與數值，以減少不必要的空間使用。

本次實作採用十字鏈結串列（Orthogonal Linked List），每個非零項目由一個節點表示，節點包含：

- `row`：元素所在的列。
- `col`：元素所在的欄。
- `value`：元素的數值。
- `right`：連接同一列的下一個非零節點。
- `down`：連接同一欄的下一個非零節點。

透過 `right` 與 `down` 兩個方向的指標，使同一個節點能同時參與列與欄的鏈結。

除了基本的矩陣儲存結構，也需要實作輸入、輸出、複製建構子、指定運算子、解構子、矩陣加法、減法、乘法以及轉置。

### 解題策略

程式主要分成三個部分：

**1. MatrixNode**

負責建立矩陣節點，儲存非零元素的列、欄、數值，以及兩個方向的鏈結指標。每個非零元素只需要一個節點，就能同時串接在列鏈結與欄鏈結中。

**2. Matrix**

負責管理矩陣本身，包含共用的 `header`、獨立的 `dimension` 節點，以及矩陣的列數、欄數與非零項數量。

其中，`header` 作為列與欄循環鏈結串列的共用表頭；`dimension` 則負責記錄矩陣維度與非零項數量。

列方向透過 `right` 連接，欄方向透過 `down` 連接，兩個方向都維持循環鏈結結構。

**3. NodePool**

負責管理可重複使用的節點。當矩陣刪除元素或釋放資源時，不會立即將節點全部交還給系統，而是先放回可用節點串列。之後建立新節點時，可以優先使用已回收的節點。

這樣可以集中管理動態記憶體，也能減少重複配置與釋放節點的操作。

### 主要功能實作

- **插入與刪除：** 插入節點時，同時維護列與欄兩個方向的鏈結順序；刪除時則從兩個方向解除連結。
- **加法與減法：** 逐一合併兩個矩陣的非零項，若相同位置的結果為零，就將該節點移除。
- **乘法：** 依照矩陣乘法規則，配對 A 的列與 B 的欄，計算對應元素的乘積並累加。
- **轉置：** 將每個非零項的列與欄交換，建立新的矩陣。
- **複製與指定：** 採用深層複製，讓不同矩陣各自管理自己的節點，避免共用節點造成記憶體問題。

## 程式實作

```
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
```

## 效能分析

令：

- \(r\)：矩陣列數。
- \(c\)：矩陣欄數。
- \(t_A\)：矩陣 A 的非零項數量。
- \(t_B\)：矩陣 B 的非零項數量。
- \(d\)：單一列或欄中需要搜尋的節點數量上限。
- \(t_{res}\)：運算結果的非零項數量。

### 時間複雜度

| 函式 | 時間複雜度 | 說明 |
| :--- | :---: | :--- |
| `operator>>` | \(O(r+c+nd)\) | 初始化矩陣並逐筆插入非零項 |
| `operator<<` | \(O(r+t_A)\) | 依序走訪列鏈結並輸出非零項 |
| 複製建構子 | \(O(r+c+t_A d)\) | 逐一複製非零節點並建立兩方向鏈結 |
| 指定運算子 | \(O(r+c+t_A d)\) | 回收原有節點後重新複製 |
| 解構子 | \(O(t_A)\) | 逐一回收矩陣中的非零節點 |
| 加法 | \(O(r+c+(t_A+t_B)d)\) | 合併兩矩陣的非零項 |
| 減法 | \(O(r+c+(t_A+t_B)d)\) | 將 B 的非零項取負後進行合併 |
| 乘法 | \(O(t_A t_B+t_{res}d)\) | 配對 A 的列與 B 的欄，並累加乘積 |
| 轉置 | \(O(r+c+t_A d)\) | 交換列與欄後重新建立鏈結 |

**輸入與輸出**

輸入時需要建立矩陣的表頭與維度節點，接著逐筆讀取非零項目。每次插入需要尋找適當的位置，並維護列與欄兩個方向的鏈結，因此最壞情況下單次插入的時間複雜度為 \(O(d)\)。

輸出時只需要依照列方向走訪非零節點，不需要逐一檢查矩陣中的零元素，因此時間複雜度為 \(O(r+t_A)\)。

**加法與減法**

加法與減法會逐一走訪兩個矩陣的非零項目，將相同位置的數值合併。

當兩個元素相加後結果為零時，會將該節點從列與欄兩個方向移除，避免保留不必要的零元素。

由於每次插入或尋找節點都可能需要搜尋鏈結串列，因此最壞情況下時間複雜度為 \(O(r+c+(t_A+t_B)d)\)。

**乘法**

矩陣乘法首先檢查 A 的欄數是否等於 B 的列數。

接著，利用 A 的列鏈結與 B 的欄鏈結尋找可以相乘的元素，將乘積累加至結果矩陣對應的位置。

由於每個非零元素都可能需要與另一個矩陣中的非零元素進行配對，因此配對過程最壞可達 \(O(t_A t_B)\)。此外，結果矩陣在累加時仍需要搜尋對應位置，因此還會產生額外的鏈結搜尋成本。

**轉置**

轉置會將原本的 `(row, col)` 交換成 `(col, row)`，並將元素插入新的矩陣。

因為每個非零項都需要重新建立兩個方向的鏈結，所以轉置的時間複雜度取決於非零項數量與插入時的搜尋成本。

### 空間複雜度

| 項目 | 空間複雜度 | 說明 |
| :--- | :---: | :--- |
| 一個矩陣 | \(O(t_A+1)\) | 包含非零節點、共用表頭與維度節點 |
| 加法／減法 | \(O(t_A+t_B+1)\) | 需要額外建立結果矩陣 |
| 乘法 | \(O(t_{res}+1)\) | 儲存乘法結果中的非零項 |
| 轉置 | \(O(t_A+1)\) | 建立轉置後的非零節點 |

NodePool 會額外管理已回收的節點，因此實際配置的記憶體還會受到節點池中可用節點數量影響。

### 與其他表示法比較

相較於一般二維陣列，稀疏矩陣鏈結串列只儲存非零元素，當矩陣中零元素比例很高時，可以減少記憶體使用量。

相較於循序三元組陣列，十字鏈結串列能同時沿著列與欄方向走訪，不需要為了尋找欄資料而重新掃描整個資料結構。

不過，鏈結串列需要額外儲存指標，也會增加節點配置與搜尋的成本。因此，實際效率仍然取決於矩陣的稀疏程度與使用情境。

## 測試與驗證

### 測試資料

使用兩個 \(2 \times 2\) 矩陣進行測試。

**矩陣 A**

\[
A=
\begin{bmatrix}
1 & 2\\
0 & 0
\end{bmatrix}
\]

**矩陣 B**

\[
B=
\begin{bmatrix}
0 & 3\\
0 & 4
\end{bmatrix}
\]

輸入資料：

```text
2 2
0 0 1
0 1 2
-1 -1 -1

2 2
0 1 3
1 1 4
-1 -1 -1
```

### 測試結果

**1. 矩陣加法**

\[
A+B=
\begin{bmatrix}
1 & 5\\
0 & 4
\end{bmatrix}
\]

預期非零項目：

```text
2 2 3
0 0 1
0 1 5
1 1 4
```

**2. 矩陣減法**

\[
A-B=
\begin{bmatrix}
1 & -1\\
0 & -4
\end{bmatrix}
\]

預期非零項目：

```text
2 2 3
0 0 1
0 1 -1
1 1 -4
```

**3. 矩陣乘法**

\[
AB=
\begin{bmatrix}
0 & 11\\
0 & 0
\end{bmatrix}
\]

預期非零項目：

```text
2 2 1
0 1 11
```

**4. 矩陣轉置**

\[
A^T=
\begin{bmatrix}
1 & 0\\
2 & 0
\end{bmatrix}
\]

預期非零項目：

```text
2 2 2
0 0 1
1 0 2
```

### 測試項目


| 測試項目 | 測試方式 | 驗證結果 |
| :--- | :--- | :--- |
| 矩陣輸入 | 輸入矩陣維度及非零項目 | 確認矩陣資料正確建立 |
| 矩陣輸出 | 輸出矩陣內容 | 確認非零項目依列、欄順序排列 |
| 複製建構子 | 使用矩陣 A 建立新矩陣 | 確認複製後資料正確且彼此獨立 |
| 指定運算子 | 將矩陣 A 指定給另一個矩陣 | 確認指定後資料正確 |
| 矩陣加法 | 計算 A + B | 結果為 (0,0)=1、(0,1)=5、(1,1)=4 |
| 矩陣減法 | 計算 A - B | 結果為 (0,0)=1、(0,1)=-1、(1,1)=-4 |
| 矩陣乘法 | 計算 A × B | 結果為 (0,1)=11 |
| 矩陣轉置 | 計算 A 的轉置 | 結果為 (0,0)=1、(1,0)=2 |
| 節點回收 | 執行矩陣刪除與解構 | 確認節點能回收到 NodePool |


## 申論及開發報告

### 限制與可改進之處

1. **鏈結串列搜尋仍有成本。**

   雖然十字鏈結串列可以同時沿著列與欄方向走訪，但在插入或尋找特定元素時，仍然需要逐一搜尋鏈結節點。當矩陣非零項目增加時，搜尋時間也會跟著增加。

2. **乘法仍有改善空間。**

   目前乘法透過列與欄的非零項目進行配對，並將結果累加至結果矩陣。若結果矩陣較大，反覆搜尋插入位置會增加執行時間，未來可以使用額外的累加結構改善效率。

3. **節點池需要額外管理。**

   NodePool 能夠回收與重複利用節點，但也增加了記憶體管理的複雜度。必須確保節點在回收前已經從矩陣的列與欄鏈結中解除，避免產生無效指標。

### 心得

一開始接觸稀疏矩陣的十字鏈結串列時，最難理解的地方是同一個節點為什麼可以同時連接列與欄。後來透過分別觀察 `right` 和 `down` 兩個方向，才逐漸理解這種結構的運作方式。

這次實作也讓我更熟悉雙循環鏈結串列、動態記憶體管理，以及 C++ 複製建構子和運算子多載的應用。

另外，透過 NodePool 回收節點，也讓我更清楚理解節點的生命週期，以及如何避免重複配置與釋放記憶體。