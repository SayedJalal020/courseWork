#include <iostream>
#include <string>
#include <typeinfo>
using std::cout;
using std::string;
static void f1(const string &t)
{cout << "\n============================================================\n"; cout << t << "\n";
cout << "============================================================\n";}
static void f2(int n, const string &t) { cout << "\n--- Example " << n << ": " << t << " ---\n"; };
int main(){
cout << "C++ Demo: Static typing + Weak typing\n";
cout << "====================================\n";
cout << "This program prints labeled examples you can read step-by-step.\n";
f1("PART A — STATIC TYPING (checked by the compiler BEFORE running)");
f2(1, "Variables have fixed types");
int age = 16; double gpa = 3.75; string name = "Alex";
cout << "age  (int)    = " << age << "\n";
cout << "gpa  (double) = " << gpa << "\n";
cout << "name (string) = " << name << "\n";
f2(2, "The compiler rejects invalid assignments (try uncommenting)");
cout << "These lines are commented so the program still compiles.\n";
cout << "Action: Uncomment one line above and recompile to see the error.\n";
f2(3, "Types influence what code runs (chosen based on type)");
auto f3 = [](int) { return "f3(int) was called"; };
auto f4 = [](double) { return "f4(double) was called"; };
cout << f3(age) << "\n"; cout << f4(gpa) << "\n";
f1("PART B — WEAK TYPING (implicit conversions + explicit casts)");
f2(1, "Implicit promotion in math (int -> double)");
int a = 5; double b = 2.0; cout << "Compute: 5 / 2.0\n";
cout << "Result : " << (a / b) << "  (the int 5 is promoted to double)\n";
f2(2, "Integer division surprise (5/2 is NOT 2.5)");
int x = 5, y = 2; cout << "5/2   = " << (x / y) << "  (int division)\n";
cout << "5/2.0 = " << (x / 2.0) << "  (double division)\n";
f2(3, "Explicit cast can change meaning (double -> int truncation)");
double pi = 3.14159; cout << "pi = " << pi << "\n";
cout << "static_cast<int>(pi) = " << static_cast<int>(pi) << "  (drops decimals)\n";
f2(4, "char behaves like a small integer (implicit char -> int)");
char letter = 'A'; int code = letter;
cout << "letter = '" << letter << "'\n";
cout << "As a number (int) = " << code << "\n";
f2(5, "Signed/unsigned mixing pitfall (can produce huge results)");
unsigned u = 1; int neg = -2; auto f5 = u + neg;
cout << "unsigned u = 1\n";
cout << "int neg = -2\n";
cout << "u + neg = " << f5  << "\n";
cout << "Reason: -2 is converted to a large unsigned value before addition.\n";
f1("SUMMARY (what you should remember)");
cout << "STATIC TYPING:\n";
cout << "  - The compiler checks types and stops many mistakes before the program runs.\n";
cout << "  - Uncomment the 'COMPILE ERROR' lines to watch the compiler protect you.\n\n";
cout << "WEAK TYPING:\n";
cout << "  - C++ allows implicit conversions (and explicit casts) between many types.\n";
cout << "  - This is powerful, but it can also cause surprising bugs.\n";
return 0;
}
