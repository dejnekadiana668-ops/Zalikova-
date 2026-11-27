#include <iostream>
#include <string>
using namespace std;

struct Stats {
    long long comparisons = 0, writes = 0;
};

int listCreated = 0, listDeleted = 0;
int treeCreated = 0, treeDeleted = 0;

void swapA(int a[], int i, int j, Stats& s) {
    if (i == j) return;
    int t = a[i];
    a[i] = a[j];
    a[j] = t;
    s.writes += 2;
}

int partitionLomuto(int a[], int l, int r, Stats& s) {
    int pivot = a[r], i = l - 1;

    for (int j = l; j < r; j++) {
        s.comparisons++;
        if (a[j] <= pivot)
            swapA(a, ++i, j, s);
    }

    swapA(a, i + 1, r, s);
    return i + 1;
}

void quickSort(int a[], int l, int r, Stats& s) {
    while (l < r) {
        int p = partitionLomuto(a, l, r, s);

        if (p - l < r - p) {
            quickSort(a, l, p - 1, s);
            l = p + 1;
        }
        else {
            quickSort(a, p + 1, r, s);
            r = p - 1;
        }
    }
}

void selectionSort(int a[], int n, Stats& s) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;

        for (int j = i + 1; j < n; j++) {
            s.comparisons++;
            if (a[j] < a[m]) m = j;
        }

        swapA(a, i, m, s);
    }
}

bool sorted(const int a[], int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return false;
    return true;
}

bool equalArrays(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return false;
    return true;
}

bool sameValues(const int a[], const int b[], int n) {
    bool* used = new bool[n] {};

    for (int i = 0; i < n; i++) {
        int j = 0;

        while (j < n && (used[j] || a[i] != b[j]))
            j++;

        if (j == n) {
            delete[] used;
            return false;
        }

        used[j] = true;
    }

    delete[] used;
    return true;
}

void printArray(const int a[], int n) {
    cout << "[";

    for (int i = 0; i < n; i++)
        cout << a[i] << (i + 1 < n ? ", " : "");

    cout << "]\n";
}

int linearSearch(const int a[], int n, int key, long long& c) {
    c = 0;

    for (int i = 0; i < n; i++) {
        c++;
        if (a[i] == key) return i;
    }

    return -1;
}

int binarySearch(const int a[], int n, int key, long long& c) {
    int l = 0, r = n - 1;
    c = 0;

    while (l <= r) {
        int m = l + (r - l) / 2;
        c++;

        if (a[m] == key) return m;

        c++;
        if (a[m] < key) l = m + 1;
        else r = m - 1;
    }

    return -1;
}

bool testSort(const int source[], int n) {
    int* a = new int[n];
    int* b = new int[n];

    for (int i = 0; i < n; i++)
        a[i] = b[i] = source[i];

    Stats x, y;
    quickSort(a, 0, n - 1, x);
    selectionSort(b, n, y);

    bool ok = sorted(a, n) && sorted(b, n) &&
        sameValues(a, source, n) &&
        sameValues(b, source, n) &&
        equalArrays(a, b, n);

    delete[] a;
    delete[] b;

    return ok;
}

void testArrays() {
    int one[] = { -5 };
    int repeat[] = { 4, 2, 4, 1, 2, 4 };
    int neg[] = { -8, -1, -15, -3 };
    int asc[] = { 1, 2, 3, 4, 5 };
    int desc[] = { 5, 4, 3, 2, 1 };
    long long c;

    cout << "\nПеревірки масивів\n";
    cout << "Порожній: " << (testSort(nullptr, 0) ? "OK" : "ПОМИЛКА") << '\n';
    cout << "Один елемент: " << (testSort(one, 1) ? "OK" : "ПОМИЛКА") << '\n';
    cout << "Повтори: " << (testSort(repeat, 6) ? "OK" : "ПОМИЛКА") << '\n';
    cout << "Від'ємні: " << (testSort(neg, 4) ? "OK" : "ПОМИЛКА") << '\n';
    cout << "Відсортований: " << (testSort(asc, 5) ? "OK" : "ПОМИЛКА") << '\n';
    cout << "Зворотний: " << (testSort(desc, 5) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Прямий пошук: "
        << (linearSearch(one, 1, -5, c) == 0 &&
            linearSearch(one, 1, 10, c) == -1 ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Бінарний пошук: "
        << (binarySearch(asc, 5, 3, c) == 2 &&
            binarySearch(asc, 5, 9, c) == -1 ? "OK" : "ПОМИЛКА") << '\n';
}

int* generateArray(int n) {
    int* a = new int[n];

    for (int i = 0; i < n; i++)
        a[i] = ((37 * i + 77) % 1009) - 504;

    return a;
}

void experiment() {
    int sizes[] = { 100, 1000, 3000 };

    cout << "\nПорівняльний експеримент\n";

    for (int n : sizes) {
        int* original = generateArray(n);
        int* ref = new int[n];

        for (int i = 0; i < n; i++)
            ref[i] = original[i];

        Stats rs;
        quickSort(ref, 0, n - 1, rs);

        for (int order = 0; order < 3; order++) {
            int* a = new int[n];
            int* b = new int[n];

            for (int i = 0; i < n; i++) {
                int v = order == 0 ? original[i] :
                    (order == 1 ? ref[i] : ref[n - 1 - i]);

                a[i] = b[i] = v;
            }

            Stats x, y;
            quickSort(a, 0, n - 1, x);
            selectionSort(b, n, y);

            const char* names[] = {
                "Початковий порядок", "Зростання", "Спадання"
            };

            cout << "\nРозмір " << n << ", " << names[order] << '\n';
            cout << "QuickSort: " << x.comparisons << " порівнянь, "
                << x.writes << " записів\n";
            cout << "Вибором: " << y.comparisons << " порівнянь, "
                << y.writes << " записів\n";

            cout << "Перевірка: "
                << (sorted(a, n) && sorted(b, n) &&
                    equalArrays(a, ref, n) &&
                    equalArrays(b, ref, n) ? "OK" : "ПОМИЛКА") << '\n';

            delete[] a;
            delete[] b;
        }

        delete[] original;
        delete[] ref;
    }
}

void task1() {
    cout << "\nЗавдання 1\n";

    int src[] = {
        -21, -6, 9, -23, -8, 7, 22, -10,
        5, 20, -12, 3, 18, -14, 1, 16
    };

    const int n = 16;
    int* a = new int[n];
    int* b = new int[n];

    for (int i = 0; i < n; i++)
        a[i] = b[i] = src[i];

    Stats x, y;
    quickSort(a, 0, n - 1, x);
    selectionSort(b, n, y);

    cout << "Початковий масив: ";
    printArray(src, n);

    cout << "QuickSort: ";
    printArray(a, n);

    cout << "Сортування вибором: ";
    printArray(b, n);

    cout << "QuickSort: " << x.comparisons << " порівнянь, "
        << x.writes << " записів\n";

    cout << "Вибором: " << y.comparisons << " порівнянь, "
        << y.writes << " записів\n";

    for (int key : { 7, 100 }) {
        long long c1, c2;

        cout << "Ключ " << key << ": прямий "
            << linearSearch(src, n, key, c1) << " (" << c1
            << "), бінарний " << binarySearch(a, n, key, c2)
            << " (" << c2 << ")\n";
    }

    experiment();
    testArrays();

    delete[] a;
    delete[] b;
}

int directSearch(const string& t, const string& p,
    int result[], long long& c) {
    c = 0;
    if (p.empty()) return -1;

    int count = 0;

    for (int i = 0; i <= (int)t.size() - (int)p.size(); i++) {
        int j = 0;

        while (j < (int)p.size()) {
            c++;
            if (t[i + j] != p[j]) break;
            j++;
        }

        if (j == (int)p.size())
            result[count++] = i;
    }

    return count;
}

void prefixFunction(const string& p, int lps[], long long& c) {
    c = 0;
    if (p.empty()) return;

    lps[0] = 0;
    int len = 0;

    for (int i = 1; i < (int)p.size();) {
        c++;

        if (p[i] == p[len])
            lps[i++] = ++len;
        else if (len)
            len = lps[len - 1];
        else
            lps[i++] = 0;
    }
}

int kmpSearch(const string& t, const string& p,
    const int lps[], int result[], long long& c) {
    c = 0;
    if (p.empty()) return -1;

    int i = 0, j = 0, count = 0;

    while (i < (int)t.size()) {
        c++;

        if (t[i] == p[j]) {
            i++;
            j++;

            if (j == (int)p.size()) {
                result[count++] = i - j;
                j = lps[j - 1];
            }
        }
        else if (j)
            j = lps[j - 1];
        else
            i++;
    }

    return count;
}

void printPositions(const int a[], int n) {
    if (!n) cout << "Збігів немає";

    for (int i = 0; i < n; i++)
        cout << a[i] << ' ';

    cout << '\n';
}

bool testString(const string& t, const string& p,
    const int expected[], int count) {
    int* a = new int[t.size() + 1];
    int* b = new int[t.size() + 1];
    int* lps = new int[p.size()];

    long long x, y, z;

    int n1 = directSearch(t, p, a, x);
    prefixFunction(p, lps, z);
    int n2 = kmpSearch(t, p, lps, b, y);

    bool ok = n1 == count && n2 == count &&
        equalArrays(a, expected, count) &&
        equalArrays(b, expected, count);

    delete[] a;
    delete[] b;
    delete[] lps;

    return ok;
}

void testStrings() {
    int first[] = { 0 };
    int last[] = { 3 };
    int overlap[] = { 0, 2 };

    int temp[1], lps[1];
    long long x, y, z;

    cout << "\nПеревірки рядків\n";

    cout << "Початок: "
        << (testString("ABABXYZ", "ABAB", first, 1) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Кінець: "
        << (testString("XYZABAB", "ABAB", last, 1) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Без збігу: "
        << (testString("AAAA", "AB", nullptr, 0) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Шаблон довший: "
        << (testString("AB", "ABAB", nullptr, 0) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Перекриття: "
        << (testString("ABABA", "ABA", overlap, 2) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Порожній текст: "
        << (testString("", "A", nullptr, 0) ? "OK" : "ПОМИЛКА") << '\n';

    prefixFunction("", lps, z);

    cout << "Порожній шаблон: "
        << (directSearch("", "", temp, x) == -1 &&
            kmpSearch("", "", lps, temp, y) == -1 ? "OK" : "ПОМИЛКА") << '\n';
}

void task2() {
    cout << "\nЗавдання 2\n";

    string t = "ABACABAABACABAABACABAABCABABA";
    string p = "ABAB";

    int* a = new int[t.size() + 1];
    int* b = new int[t.size() + 1];
    int* lps = new int[p.size()];

    long long x, y, z;

    int n1 = directSearch(t, p, a, x);
    prefixFunction(p, lps, z);
    int n2 = kmpSearch(t, p, lps, b, y);

    cout << "Текст: " << t << "\nШаблон: " << p << '\n';

    cout << "Прямий пошук: ";
    printPositions(a, n1);
    cout << "Порівнянь: " << x << '\n';

    cout << "Префікс-функція: ";
    printPositions(lps, (int)p.size());
    cout << "Порівнянь побудови: " << z << '\n';

    cout << "КМП: ";
    printPositions(b, n2);
    cout << "Порівнянь пошуку: " << y << '\n';

    cout << "Результати збігаються: "
        << (n1 == n2 && equalArrays(a, b, n1) ? "OK" : "ПОМИЛКА") << '\n';

    cout << "Бойєр-Мур: символ C відсутній у шаблоні ABAB, "
        << "тому зсув після першого вікна дорівнює 4.\n";

    testStrings();

    delete[] a;
    delete[] b;
    delete[] lps;
}

struct ListNode {
    int value;
    ListNode* next;

    ListNode(int v) : value(v), next(nullptr) {
        listCreated++;
    }
};

class LinkedList {
    ListNode* head;
    ListNode* tail;

public:
    LinkedList() : head(nullptr), tail(nullptr) {}

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void addFront(int v) {
        ListNode* p = new ListNode(v);
        p->next = head;
        head = p;

        if (!tail) tail = p;
    }

    void addBack(int v) {
        ListNode* p = new ListNode(v);

        if (!head) head = tail = p;
        else {
            tail->next = p;
            tail = p;
        }
    }

    ListNode* find(int v) const {
        for (ListNode* p = head; p; p = p->next)
            if (p->value == v) return p;

        return nullptr;
    }

    bool insertAfter(int key, int v) {
        ListNode* p = find(key);
        if (!p) return false;

        ListNode* q = new ListNode(v);
        q->next = p->next;
        p->next = q;

        if (tail == p) tail = q;

        return true;
    }

    int removeAll(int v) {
        int count = 0;

        while (head && head->value == v) {
            ListNode* p = head;
            head = head->next;
            delete p;
            listDeleted++;
            count++;
        }

        for (ListNode* p = head; p && p->next;) {
            if (p->next->value == v) {
                ListNode* q = p->next;
                p->next = q->next;

                if (tail == q) tail = p;

                delete q;
                listDeleted++;
                count++;
            }
            else p = p->next;
        }

        if (!head) tail = nullptr;

        return count;
    }

    int count() const {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) n++;
        return n;
    }

    void print() const {
        if (!head) {
            cout << "Порожній список\n";
            return;
        }

        for (ListNode* p = head; p; p = p->next)
            cout << p->value << (p->next ? " -> " : "\n");
    }

    void clear() {
        while (head) {
            ListNode* p = head;
            head = head->next;
            delete p;
            listDeleted++;
        }

        tail = nullptr;
    }

    ~LinkedList() {
        clear();
    }
};

void testList() {
    cout << "\nЗавдання 3. Перевірка списку\n";

    LinkedList l;

    bool emptyCorrect = l.count() == 0;

    l.addBack(10);

    bool oneNodeCorrect =
        l.count() == 1 &&
        l.find(10) &&
        !l.find(20);

    cout << "Перевірка списку з одним вузлом: "
        << (oneNodeCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;

    l.addFront(5);
    l.addBack(15);

    bool addCorrect = l.count() == 3;

    l.insertAfter(10, 12);

    bool insertCorrect = l.count() == 4;

    bool missingCorrect = !l.find(100);

    l.addBack(10);
    int removed = l.removeAll(10);

    bool removeCorrect = removed == 2 && !l.find(10);

    l.clear();

    bool clearCorrect = l.count() == 0;

    cout << "Перевірка порожнього списку: "
        << (emptyCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;

    cout << "Перевірка додавання елементів: "
        << (addCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;

    cout << "Перевірка вставлення елемента: "
        << (insertCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;

    cout << "Перевірка пошуку відсутнього елемента: "
        << (missingCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;

    cout << "Перевірка видалення повторень: "
        << (removeCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;

    cout << "Перевірка очищення списку: "
        << (clearCorrect ? "УСПІШНО" : "ПОМИЛКА") << endl;
}

void task3() {
    cout << "\nЗавдання 3\n";

    int values[] = { -21, -6, 9, -23, -8, 7, 22, -10 };
    LinkedList l;

    for (int v : values) l.addBack(v);

    cout << "Початковий список:\n";
    l.print();

    l.addFront(50);
    l.addBack(9);
    l.addBack(60);

    cout << "Після додавання:\n";
    l.print();

    cout << "Пошук 9: "
        << (l.find(9) ? "знайдено" : "не знайдено") << '\n';

    cout << "Вставлення 107: "
        << (l.insertAfter(9, 107) ? "успішно" : "не виконано") << '\n';

    cout << "Після вставлення:\n";
    l.print();

    cout << "Видалено значень 9: " << l.removeAll(9) << '\n';

    cout << "Після видалення:\n";
    l.print();

    cout << "Кількість вузлів: " << l.count() << '\n';

    l.clear();
    testList();
}

struct TreeNode {
    int key;
    TreeNode* left, * right;

    TreeNode(int v) : key(v), left(nullptr), right(nullptr) {
        treeCreated++;
    }
};

TreeNode* insertNode(TreeNode* r, int v) {
    if (!r) return new TreeNode(v);

    if (v < r->key) r->left = insertNode(r->left, v);
    else if (v > r->key) r->right = insertNode(r->right, v);

    return r;
}

bool searchNode(TreeNode* r, int v, int& c) {
    while (r) {
        c++;

        if (r->key == v) return true;

        r = v < r->key ? r->left : r->right;
    }

    return false;
}

void inorder(TreeNode* r) {
    if (r) {
        inorder(r->left);
        cout << r->key << ' ';
        inorder(r->right);
    }
}

void preorder(TreeNode* r) {
    if (r) {
        cout << r->key << ' ';
        preorder(r->left);
        preorder(r->right);
    }
}

void postorder(TreeNode* r) {
    if (r) {
        postorder(r->left);
        postorder(r->right);
        cout << r->key << ' ';
    }
}

int height(TreeNode* r) {
    if (!r) return 0;

    int a = height(r->left);
    int b = height(r->right);

    return 1 + (a > b ? a : b);
}

int rangeCount(TreeNode* r, int low, int high) {
    if (!r) return 0;

    return (r->key >= low && r->key <= high) +
        (r->key > low ? rangeCount(r->left, low, high) : 0) +
        (r->key < high ? rangeCount(r->right, low, high) : 0);
}

TreeNode* minimum(TreeNode* r) {
    while (r && r->left) r = r->left;
    return r;
}

TreeNode* deleteNode(TreeNode* r, int v) {
    if (!r) return nullptr;

    if (v < r->key)
        r->left = deleteNode(r->left, v);
    else if (v > r->key)
        r->right = deleteNode(r->right, v);
    else {
        if (!r->left || !r->right) {
            TreeNode* p = r->left ? r->left : r->right;
            delete r;
            treeDeleted++;
            return p;
        }

        TreeNode* p = minimum(r->right);
        r->key = p->key;
        r->right = deleteNode(r->right, p->key);
    }

    return r;
}

void clearTree(TreeNode* r) {
    if (!r) return;

    clearTree(r->left);
    clearTree(r->right);

    delete r;
    treeDeleted++;
}

void collect(TreeNode* r, int a[], int& i) {
    if (r) {
        collect(r->left, a, i);
        a[i++] = r->key;
        collect(r->right, a, i);
    }
}

bool checkTree(TreeNode* r, const int expected[], int n) {
    int* a = new int[n + 1];
    int i = 0;

    collect(r, a, i);

    bool ok = i == n && equalArrays(a, expected, n);

    delete[] a;
    return ok;
}

void testTree() {
    cout << "\nПеревірки BST\n";

    TreeNode* r = nullptr;

    cout << "Порожнє: "
        << (height(r) == 0 ? "OK" : "ПОМИЛКА") << '\n';

    r = insertNode(r, 10);
    r = insertNode(r, 10);

    int one[] = { 10 };

    cout << "Повторне вставлення: "
        << (checkTree(r, one, 1) ? "OK" : "ПОМИЛКА") << '\n';

    int c = 0;

    cout << "Пошук відсутнього: "
        << (!searchNode(r, 100, c) ? "OK" : "ПОМИЛКА") << '\n';

    r = deleteNode(r, 100);

    cout << "Видалення відсутнього: "
        << (checkTree(r, one, 1) ? "OK" : "ПОМИЛКА") << '\n';

    clearTree(r);

    r = nullptr;
    for (int v : { 10, 5, 15 }) r = insertNode(r, v);

    r = deleteNode(r, 5);
    int leaf[] = { 10, 15 };

    cout << "Видалення листка: "
        << (checkTree(r, leaf, 2) ? "OK" : "ПОМИЛКА") << '\n';

    clearTree(r);

    r = nullptr;
    for (int v : { 10, 5, 3 }) r = insertNode(r, v);

    r = deleteNode(r, 5);
    int child[] = { 3, 10 };

    cout << "Одна дитина: "
        << (checkTree(r, child, 2) ? "OK" : "ПОМИЛКА") << '\n';

    clearTree(r);

    r = nullptr;
    for (int v : { 10, 5, 15, 12, 17 }) r = insertNode(r, v);

    r = deleteNode(r, 15);
    int two[] = { 5, 10, 12, 17 };

    cout << "Дві дитини: "
        << (checkTree(r, two, 4) ? "OK" : "ПОМИЛКА") << '\n';

    clearTree(r);

    r = nullptr;
    for (int v : { 20, 10, 30, 25, 35 }) r = insertNode(r, v);

    r = deleteNode(r, 20);
    int root[] = { 10, 25, 30, 35 };

    cout << "Видалення кореня: "
        << (checkTree(r, root, 4) ? "OK" : "ПОМИЛКА") << '\n';

    clearTree(r);
}

void task4() {
    cout << "\nЗавдання 4\n";

    int values[] = { 27, 17, 37, 12, 22, 32, 42, 19, 24 };
    TreeNode* r = nullptr;

    for (int v : values) r = insertNode(r, v);

    r = insertNode(r, 22);

    cout << "Симетричний обхід: ";
    inorder(r);

    cout << "\nПрямий обхід: ";
    preorder(r);

    cout << "\nЗворотний обхід: ";
    postorder(r);

    cout << "\nВисота: " << height(r) << '\n';

    cout << "Ключів у [17, 32]: "
        << rangeCount(r, 17, 32) << '\n';

    for (int key : { 22, -100 }) {
        int c = 0;

        cout << "Пошук " << key << ": "
            << (searchNode(r, key, c) ? "знайдено" : "не знайдено")
            << ", порівнянь = " << c << '\n';
    }

    for (int key : { 12, 22, 27 }) {
        r = deleteNode(r, key);

        cout << "Після видалення " << key << ": ";
        inorder(r);
        cout << '\n';
    }

    clearTree(r);
    testTree();
}

int main() {
    setlocale(LC_ALL, "");

    cout << "Залікова практична робота\n";
    cout << "Варіант 07\n";

    task1();
    task2();
    task3();
    task4();

    cout << "\nПеревірка пам'яті\n";

    cout << "Список: створено " << listCreated
        << ", видалено " << listDeleted << '\n';

    cout << "Дерево: створено " << treeCreated
        << ", видалено " << treeDeleted << '\n';

    cout << "Результат: "
        << (listCreated == listDeleted &&
            treeCreated == treeDeleted ? "OK" : "ПОМИЛКА") << '\n';

    return 0;
}
