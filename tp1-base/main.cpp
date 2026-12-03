#include <iostream>

int main()
{
    using std::cout;

    cout << "helloworld\n";

    int a = 239; // 1.

    // 2.
    cout << "valeur de a:" << a << "\n";
    cout << "adresse memoire de a:" << &a << "\n";

    cout << "\n";
    int *p; // 3.
    // 4
    cout << "valeur de p: " << p << "\n";
    cout << "adresse de p: " << &p << "\n";
    cout << "valeur pointé par p: " << *p << "\n";

    cout << "\n";
    p = nullptr; // 5
    // 6
    cout << "valeur de p: " << p << "\n";
    cout << "adresse memoire de p: " << &p << "\n";
    cout << "\n";

    p = &a; // 7
    // 8
    cout << "valeur de p: " << p << "\n";
    cout << "adresse de p: " << &p << "\n";
    cout << "valeur pointé par p: " << *p << "\n";
    cout << "\n";

    // 9
    /*int &dommage;
    cout << dommage;*/

    // 10
    int &r = a;
    // 11
    cout << "valeur de r: " << r << "\n";
    cout << "adresse de r: " << &r << "\n";
    cout << "\n";

    // 12 
    cout << sizeof(r);
    cout << sizeof(a);
    
    
}