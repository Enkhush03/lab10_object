#include <iostream>   
#include <cmath>      
#include <cstdlib>    // Санамсаргүй тоо үүсгэх rand() функц
#include <ctime>      // Цагийн функц - srand() дуудахад хэрэгтэй
using namespace std;  

// Node Template Class 
template <class T>    // T нь ямар ч төрөл байж болно (int, float, Shape* )
class Node {
public:
    T data;           
    Node<T>* next;    // Дараагийн node руу заах pointer
    // Байгуулагч нь шинэ node үүсгэхэд дуудагдана
    // d гэсэн өгөгдөл хүлээж авч, next-ийг nullptr болгоно
    Node(T d) : data(d), next(nullptr) {}
};

//LinkedList Template Class
template <class T>   
class LinkedList {
private:
    Node<T>* head;    // Жагсаалтын эхний node руу заах pointer
    int size;         // Жагсаалтын элементийн тоо
    
public:
    // Байгуулагч хоосон жагсаалт үүсгэнэ
    LinkedList() : head(nullptr), size(0) {}
    // Жагсаалтын сүүлд шинэ элемент нэмнэ
    void add(T t) {
        Node<T>* newNode = new Node<T>(t);
        // Хэрэв жагсаалт хоосон бол 
        if (head == nullptr) {
            head = newNode;  // Шинэ node эхний node болгоно
        } 
        else {
            Node<T>* temp = head;  // temp нь эхнээс эхэлнэ
            while (temp->next != nullptr) {
                temp = temp->next;  // Дараагийн node руу шилжинэ
            }
            // Сүүлийн node-ийн next-ийг шинэ node-руу заана
            temp->next = newNode;
        }
        size++;  // Элементийн тоог нэмэгдүүлнэ
    }
    // Тодорхой байрлал (index) дээр элемент оруулна
    void insert(T t, int index) {
        if (index < 0 || index > size) {
            cout << "Invalid index!" << endl;
            return;  
        }
        Node<T>* newNode = new Node<T>(t);
        // 3. Хэрэв эхэнд оруулах бол 
        if (index == 0) {
            newNode->next = head;  // Шинэ node-ны next нь одоогийн head
            head = newNode;        // head-ийг шинэ node болгоно
        } 
        else {
            Node<T>* temp = head; 
            for (int i = 0; i < index - 1; i++) {
                temp = temp->next;
            }
            newNode->next = temp->next;
            temp->next = newNode;
        }
        size++;  
    }
    // index дүгээр элементийн утгыг буцаана
    T get(int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range!"); 
        }
        Node<T>* temp = head;
        for (int i = 0; i < index; i++) {
            temp = temp->next;  
        }
        return temp->data;
    }
    // index дүгээр элементийг устгана
    void deleteAt(int index) {
        if (index < 0 || index >= size) {
            cout << "Invalid index!" << endl;
            return;
        }
        Node<T>* toDelete;
        if (index == 0) {
            toDelete = head;       // Устгах  = head
            head = head->next;     // head-ийг дараагийнх болгоно
        } 
        else {
            Node<T>* temp = head;
            for (int i = 0; i < index - 1; i++) {
                temp = temp->next;
            }
            toDelete = temp->next;      
            temp->next = toDelete->next;   
        }
        delete toDelete;
        size--; 
    }
    // Жагсаалтын элементийн тоог буцаана
    int length() {
        return size;
    }
    // vector шиг list[i] гэж хандаж болгоно
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range!");
        }
        Node<T>* temp = head;
        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }
        return temp->data;
    }
    // Дүрсүүдийг талбайгаар эрэмбэлнэ (Bubble Sort алгоритм)
    // Багаас их рүү эрэмбэлнэ
    void sortByArea() {
        if (size < 2) return;
    //bubble sort
        for (int i = 0; i < size - 1; i++) {
            Node<T>* current = head;      
            Node<T>* next = head->next;  
            Node<T>* prev = nullptr;     
            
            // Дотор давталт - хос хосоороо харьцуулна
            for (int j = 0; j < size - i - 1; j++) {
                //Хэрэв одоогийн талбай > дараагийнхаас ИХ бол СОЛИНО
                if (current->data->area() > next->data->area()) {
                    // Хэрэв current нь эхний node бол
                    if (prev == nullptr) {
                        head = next;  // head-ийг next болгоно
                    } 
                    else {
                        prev->next = next;
                    }
                    current->next = next->next;
                    next->next = current;        
                    prev = next;          
                    next = current->next;  
                } 
                else {
                    prev = current;     
                    current = next;   
                    next = next->next;  
                }
            }
        }
    }
    
    //  DESTRUCTOR  LinkedList объект устахад автоматаар дуудагдана
    ~LinkedList() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* next = current->next;
            delete current;                  
            current = next;                 
        }
    }
};
// эх класс
class Shape {
protected: 
    string name;    
    static int number; 
    float r;         
public:
    Shape(string n = "Shape", float rr = 0) {
        this->name = n;  
        this->r = rr;    
        number++;       
    }
    // утга оноох
    void setName(string n) { this->name = n; }
    void setR(float rr) { this->r = rr; }
    //утга авах
    string getName() { return this->name; }
    float getR() { return this->r; }
    // Static функцууд - объект үүсгэхгүйгээр дуудаж болно
    static int getnumber() { return number; }
    static void setnumber(int n) { number = n; }
    // Virtual destructor - дэд класс зөв устгагдахын тулд
    virtual ~Shape() {
        number--;  // Объект устахад тоог бууруулна
    }
};
// Static гишүүнийг тодорхойлох 
int Shape::number = 0;
class TwoDShape : public Shape { 
public:

    virtual float area() = 0;       // Талбай тооцоолох
    virtual float perimeter() = 0;  // Периметр тооцоолох
    virtual void print() = 0;       // Мэдээллийг хэвлэх
    TwoDShape(string n = "2D Shape", float rr = 0) : Shape(n, rr) {}
};
class Triangle : public TwoDShape {
private:
    float x1, y1, x2, y2, x3, y3;
public:
    // Байгуулагч: Дээд орой болон талын уртаар гурвалжин үүсгэнэ
    Triangle(float x, float y, float side, string n = "Triangle") 
        : TwoDShape(n, side) {  // Эх классын байгуулагч дуудна
        this->x1 = x;  // Дээд оройн x координат
        this->y1 = y;  // Дээд оройн y координат
        Vertices();    // Бусад 2 оройг тооцоолно
    }
    // Оройн координатуудыг тооцоолох
    void Vertices() {
        float h = (sqrt(3)/2) * this->r;
        // Зүүн доод орой B
        this->x2 = this->x1 - this->r/2;  
        this->y2 = this->y1 - h;      
        // Баруун доод орой C
        this->x3 = this->x1 + this->r/2;  
        this->y3 = this->y1 - h;         
    }
    float area() override { 
        return (sqrt(3)/4) * pow(this->r, 2); 
    }
    float perimeter() override { 
        return 3 * this->r; 
    }
    // Мэдээллийг хэвлэх
    void print() override {
        cout << "Shape: " << this->name << endl;
        cout << "Vertices: A(" << this->x1 << "," << this->y1 
             << ") B(" << this->x2 << "," << this->y2 
             << ") C(" << this->x3 << "," << this->y3 << ")" << endl;
        cout << "Area: " << this->area() 
             << ", Perimeter: " << this->perimeter() << endl;
    }
};
class Circle : public TwoDShape {
private:
    float x_center, y_center;  // Төвийн координат
    
public:
    // Байгуулагч: Төвийн координат болон радиусаар тойрог үүсгэнэ
    Circle(float x, float y, float radius, string n = "Circle") 
        : TwoDShape(n, radius) {  // Эх классын байгуулагч дуудна
        this->x_center = x;  // Төвийн x координат
        this->y_center = y;  // Төвийн y координат
    }
    float area() override { 
        return M_PI * this->r * this->r; 
    }
    float perimeter() override { 
        return 2 * M_PI * this->r; 
    }
    void print() override {
        cout << "Shape: " << this->name << endl;
        cout << "Center: (" << this->x_center << ", " << this->y_center << ")" << endl;
        cout << "Area: " << this->area() 
             << ", Perimeter: " << this->perimeter() << endl;
    }
};
class Square : public TwoDShape {
private:
    float x, y;  // Зүүн дээд оройн координат
    
public:
    // Байгуулагч: Зүүн дээд орой болон талын уртаар дөрвөлжин үүсгэнэ
    Square(float x0, float y0, float side, string n = "Square") 
        : TwoDShape(n, side), x(x0), y(y0) {}  // Initializer list ашиглана
    
    float area() override { 
        return this->r * this->r; 
    }
    
    float perimeter() override { 
        return 4 * this->r; 
    }
    void print() override {
        cout << "Shape: " << this->name << endl;
        cout << "Top-left corner: (" << this->x << "," << this->y << ")" << endl;
        cout << "Area: " << this->area() 
             << ", Perimeter: " << this->perimeter() << endl;
    }
};

int main() {
    // санамсаргүй тоо үүснэ
    srand(time(0));
    //Shape классын тоолуурыг 0 болгоно
    Shape::setnumber(0);
    // LinkedList үүсгэнэ - TwoDShape*-ийн pointer хадгална
    // TwoDShape* гэдэг нь Circle, Triangle, Square-ын аль нэгийг зааж болно
    LinkedList<TwoDShape*> list_of_shapes;
    // 20-30 хооронд санамсаргүй тоо үүсгэнэ
    // rand() % 11 = 0-10 хооронд санамсаргүй тоо
    // 20 + (0-10) = 20-30
    int numShapes = 20 + rand() % 11;
    cout<<"Random"<<numShapes<<"durs"<<endl<<endl;
    // numShapes ширхэг дүрс үүсгэнэ
    for (int i = 0; i < numShapes; i++) {
        // Санамсаргүй төрөл сонгох: 0=Circle, 1=Triangle, 2=Square
        int shapeType = rand() % 3;
        // Санамсаргүй координат үүсгэх
        // rand() % 20 = 0-19, 
        float x = (rand() % 20) - 10;
        float y = (rand() % 20) - 10;
        // Санамсаргүй хэмжээ: 1-10 хооронд
        float size = 1 + (rand() % 10);
        //  Төрлөөс хамааран дүрс үүсгэнэ
        if (shapeType == 0) {
            // Circle үүсгэж жагсаалтад нэмнэ
            // to_string(i+1) = тоог string болгоно: "Circle1", "Circle2"...
            list_of_shapes.add(new Circle(x, y, size, "Circle" + to_string(i + 1)));
        } 
        else if (shapeType == 1) {
            // Triangle үүсгэж нэмнэ
            list_of_shapes.add(new Triangle(x, y, size, "Triangle" + to_string(i + 1)));
        } 
        else {
            // Square үүсгэж нэмнэ
            list_of_shapes.add(new Square(x, y, size, "Square" + to_string(i + 1)));
        }
    }
    cout<<"Niit uussen object:"<<Shape::getnumber()<<endl;
    cout<<"Jagsaaltiin urt:"<<list_of_shapes.length()<<endl<<endl;
    // Талбайгаар эрэмбэлэх
    cout <<"Talbaigaar erembelj baina"<<endl<<endl;
    list_of_shapes.sortByArea();
    
    // Эрэмбэлсэн дүрсүүдийг хэвлэх
    cout <<"Eremblegdsn dursuud"<<endl<<endl;

    for (int i = 0; i < list_of_shapes.length(); i++) {
        // list_of_shapes[i] = i дүгээр дүрсийн pointer
        // ->print() = тэр дүрсийн print() функцийг дуудна
        list_of_shapes[i]->print();
        cout << endl;
    }
    for (int i = 0; i < list_of_shapes.length(); i++) {
        delete list_of_shapes[i]; 
    }

    return 0;
}