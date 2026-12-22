/*****************************************************************/
/* NAME: Sayed Jalal Sayed M Nasim */
/* ASGT: Activity 1 */
/* ORGN: CSUB - CMPS 3500*/
/* FILE: fixed.cpp */
/* DATE: 02/07/2026 */
/*****************************************************************/

#include <iostream>
#include <string>

using std::cout;
using std::string;

// function declartions
static void printHeader(const string& t);
static void printExample(int n, const string& t);

int main()
{
  cout << "C++ Demo: Static typing + Weak typing\n";
  cout << "====================================\n";
  cout << "This program prints labeled examples you can read step-by-step.\n";
    

  // printing header
  printHeader("PART A — STATIC TYPING (checked by the compiler BEFORE running)");
  printExample(1, "Variables have fixed types");
  
  // variubles to store age, gpa and name
  int age = 16;
  double gpa = 3.75;
  string name = "Alex";

  cout << "age  (int)    = " << age << "\n";
  cout << "gpa  (double) = " << gpa << "\n";
  cout << "name (string) = " << name << "\n";

  printExample(2, "The compiler rejects invalid assignments (try uncommenting)");
  cout << "These lines are commented so the program still compiles.\n";
  cout << "Action: Uncomment one line above and recompile to see the error.\n";

  printExample(3, "Types influence what code runs (chosen based on type)");
  auto what_is_int = [](int) { return "f3(int) was called"; };
  auto what_is_double = [](double) { return "f4(double) was called"; };

  cout << what_is_int(age) << "\n";
  cout << what_is_double(gpa) << "\n";

  printHeader("PART B — WEAK TYPING (implicit conversions + explicit casts)");
  printExample(1, "Implicit promotion in math (int -> double)");

  int a = 5;
  double b = 2.0;

  cout << "Compute: 5 / 2.0\n";
  cout << "Result : " << (a / b) << "  (the int 5 is promoted to double)\n";

  printExample(2, "Integer division surprise (5/2 is NOT 2.5)");

  int x = 5;
  int y = 2;

  cout << "5/2   = " << (x / y) << "  (int division)\n";
  cout << "5/2.0 = " << (x / 2.0) << "  (double division)\n";

  printExample(3, "Explicit cast can change meaning (double -> int truncation)");

  double pi = 3.14159;

  cout << "pi = " << pi << "\n";
  cout << "static_cast(pi) = " << static_cast<int>(pi)
       << "  (drops decimals)\n";

  printExample(4, "char behaves like a small integer (implicit char -> int)");

  char letter = 'A';
  int code = letter;

  cout << "letter = '" << letter << "'\n";
  cout << "As a number (int) = " << code << "\n";

  printExample(5, "Signed/unsigned mixing pitfall (can produce huge results)");

  // adding mixed numbers
  unsigned u = 1;
  int neg = -2;
  auto mix = u + neg;

  cout << "unsigned u = 1\n";
  cout << "int neg = -2\n";
  cout << "u + neg = " << mix << "\n";
  cout << "Reason: -2 is converted to a large unsigned value before addition.\n";

  printHeader("SUMMARY (what you should remember)");

  cout << "STATIC TYPING:\n";
  cout << "  - The compiler checks types and stops many mistakes before the "
          "program runs.\n";
  cout << "  - Uncomment the 'COMPILE ERROR' lines to watch the compiler protect you.\n\n";

  cout << "WEAK TYPING:\n";
  cout << "  - C++ allows implicit conversions (and explicit casts) between many types.\n";
  cout << "  - This is powerful, but it can also cause surprising bugs.\n";

  return 0;
}

// print header
static void printHeader(const string& t)
{
  cout << "\n============================================================\n";
  cout << t << "\n";
  cout << "============================================================\n";
}

// print example
static void printExample(int n, const string& t)
{
  cout << "\n--- Example " << n << ": " << t << " ---\n";
}

