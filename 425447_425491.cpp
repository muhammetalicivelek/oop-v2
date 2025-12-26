#include <iostream>
#include <stdexcept>

using namespace std;

// ============================================================
// 1. CLASS TANIMLARI (Header içerikleri)
// ============================================================

class DynamicArray {
private:
    int* data;        // Dinamik dizi işaretçisi
    int size;         // Mevcut eleman sayısı
    int capacity;     // Toplam kapasite

protected:
    int* getData() { return data; }
    const int* getData() const { return data; }
    int getSizeProtected() const { return size; }
    void setSize(int s) { size = s; }
    void setCapacity(int c) { capacity = c; }
    void setData(int* d) { data = d; }

public:
    DynamicArray();                              // Varsayılan constructor
    DynamicArray(int initialCapacity);           // Parametreli constructor
    DynamicArray(const DynamicArray& other);     // Copy constructor
    virtual ~DynamicArray();                     // Virtual destructor

    virtual void push(int value);
    void pop();
    int get(int index) const;
    void set(int index, int value);
    int getSize() const;
    int getCapacity() const;
    bool isEmpty() const;
    void clear();
    virtual void print() const;

    int& operator[](int index);
    const int& operator[](int index) const;
    DynamicArray operator+(const DynamicArray& other) const;
    DynamicArray& operator=(const DynamicArray& other);
    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;
    
    friend ostream& operator<<(ostream& os, const DynamicArray& arr);

private:
    void resize(); 
};

class SortedArray : public DynamicArray {
public:
    SortedArray();
    SortedArray(int initialCapacity);
    
    void push(int value) override;
    int binarySearch(int value) const;
};

class UniqueArray : public DynamicArray {
public:
    UniqueArray();
    UniqueArray(int initialCapacity);
    
    void push(int value) override;
    bool contains(int value) const;
};

// ============================================================
// 2. MAIN FONKSİYONU
// ============================================================

int main() {
    cout << "=== DynamicArray Testleri ===" << endl;
    
    DynamicArray arr1;
    arr1.push(10);
    arr1.push(20);
    arr1.push(30);
    cout << "arr1: ";
    arr1.print();
    
    arr1[1] = 25;
    cout << "arr1[1] = " << arr1[1] << endl;
    
    DynamicArray arr2;
    arr2.push(40);
    arr2.push(50);
    DynamicArray arr3 = arr1 + arr2;
    cout << "arr3 (arr1 + arr2): ";
    arr3.print();
    
    DynamicArray arr4 = arr1;
    cout << "arr4 (arr1'in kopyası): ";
    arr4.print();
    
    cout << "arr1 == arr4: " << (arr1 == arr4 ? "Evet" : "Hayır") << endl;
    cout << "arr1 (<<): " << arr1 << endl;
    
    cout << "\n=== SortedArray Testleri ===" << endl;
    SortedArray sorted;
    sorted.push(50);
    sorted.push(10);
    sorted.push(30);
    sorted.push(20);
    cout << "sorted: ";
    sorted.print();
    
    int index = sorted.binarySearch(30);
    cout << "30 bulundu, indeks: " << index << endl;
    
    cout << "\n=== UniqueArray Testleri ===" << endl;
    UniqueArray unique;
    unique.push(10);
    unique.push(20);
    unique.push(10); // Bu eklenmemeli
    unique.push(30);
    cout << "unique: ";
    unique.print();
    
    cout << "20 var mı? " << (unique.contains(20) ? "Evet" : "Hayır") << endl;
    
    cout << "\n=== Ekstra Testler ===" << endl;
    DynamicArray arr5;
    arr5.push(1); arr5.push(2); arr5.push(3);
    arr5.pop();
    cout << "arr5 (pop sonrası): "; arr5.print();
    
    arr5.clear();
    cout << "arr5 boş mu? " << (arr5.isEmpty() ? "Evet" : "Hayır") << endl;

    return 0;
}

// ============================================================
// 3. CLASS METHODLARI (CPP içerikleri)
// ============================================================

// --- DynamicArray Metotları ---
DynamicArray::DynamicArray() : size(0), capacity(2) {
    data = new int[capacity];
}

DynamicArray::DynamicArray(int initialCapacity) : size(0), capacity(initialCapacity) {
    if (capacity <= 0) capacity = 2;
    data = new int[capacity];
}

DynamicArray::DynamicArray(const DynamicArray& other) : size(other.size), capacity(other.capacity) {
    data = new int[capacity];
    for (int i = 0; i < size; i++) data[i] = other.data[i];
}

DynamicArray::~DynamicArray() { delete[] data; }

void DynamicArray::push(int value) {
    if (size >= capacity) resize();
    data[size++] = value;
}

void DynamicArray::pop() {
    if (isEmpty()) { cout << "Uyarı: Dizi zaten boş!" << endl; return; }
    size--;
}

int DynamicArray::get(int index) const {
    if (index < 0 || index >= size) throw out_of_range("Hata: Geçersiz indeks!");
    return data[index];
}

void DynamicArray::set(int index, int value) {
    if (index < 0 || index >= size) throw out_of_range("Hata: Geçersiz indeks!");
    data[index] = value;
}

int DynamicArray::getSize() const { return size; }
int DynamicArray::getCapacity() const { return capacity; }
bool DynamicArray::isEmpty() const { return size == 0; }
void DynamicArray::clear() { size = 0; }

void DynamicArray::print() const {
    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]" << endl;
}

int& DynamicArray::operator[](int index) {
    if (index < 0 || index >= size) throw out_of_range("Hata: Geçersiz indeks!");
    return data[index];
}

const int& DynamicArray::operator[](int index) const {
    if (index < 0 || index >= size) throw out_of_range("Hata: Geçersiz indeks!");
    return data[index];
}

DynamicArray DynamicArray::operator+(const DynamicArray& other) const {
    DynamicArray result(size + other.size);
    for (int i = 0; i < size; i++) result.push(data[i]);
    for (int i = 0; i < other.size; i++) result.push(other.data[i]);
    return result;
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this != &other) {
        delete[] data;
        size = other.size;
        capacity = other.capacity;
        data = new int[capacity];
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }
    return *this;
}

bool DynamicArray::operator==(const DynamicArray& other) const {
    if (size != other.size) return false;
    for (int i = 0; i < size; i++) if (data[i] != other.data[i]) return false;
    return true;
}

bool DynamicArray::operator!=(const DynamicArray& other) const { return !(*this == other); }

ostream& operator<<(ostream& os, const DynamicArray& arr) {
    os << "[";
    for (int i = 0; i < arr.size; i++) {
        os << arr.data[i];
        if (i < arr.size - 1) os << ", ";
    }
    os << "]";
    return os;
}

void DynamicArray::resize() {
    capacity *= 2;
    int* newData = new int[capacity];
    for (int i = 0; i < size; i++) newData[i] = data[i];
    delete[] data;
    data = newData;
}

// --- SortedArray Metotları ---
SortedArray::SortedArray() : DynamicArray() {}
SortedArray::SortedArray(int initialCapacity) : DynamicArray(initialCapacity) {}

void SortedArray::push(int value) {
    int* data = getData();
    int size = getSize();
    int pos = 0;
    while (pos < size && data[pos] < value) pos++;
    DynamicArray::push(value);
    data = getData(); // Resize ihtimaline karşı pointer'ı tazele
    for (int i = getSize() - 1; i > pos; i--) data[i] = data[i - 1];
    data[pos] = value;
}

int SortedArray::binarySearch(int value) const {
    const int* data = getData();
    int left = 0, right = getSize() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (data[mid] == value) return mid;
        else if (data[mid] < value) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// --- UniqueArray Metotları ---
UniqueArray::UniqueArray() : DynamicArray() {}
UniqueArray::UniqueArray(int initialCapacity) : DynamicArray(initialCapacity) {}

void UniqueArray::push(int value) {
    if (!contains(value)) DynamicArray::push(value);
    else cout << "Uyarı: " << value << " zaten mevcut, eklenmedi." << endl;
}

bool UniqueArray::contains(int value) const {
    for (int i = 0; i < getSize(); i++) if (get(i) == value) return true;
    return false;
}