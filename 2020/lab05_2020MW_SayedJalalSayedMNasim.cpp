#include <iostream>
#include <string>
#include <cctype>

using namespace std;

class CreditCard
{
    protected:
        string number;
        string type;
        int expmo, expyear;

        bool check_luhn()
        {
            // EXTRA CREDIT
            // Google/Lookup how the LUHN algorithm works
            // and implement here using number property
            int nDigits = number.length();
             
                int nSum = 0, isSecond = false;
                for (int i = nDigits - 1; i >= 0; i--) {
             
                    int d = number[i] - '0';
             
                    if (isSecond == true)
                        d = d * 2;
             
                    nSum += d / 10;
                    nSum += d % 10;
             
                    isSecond = !isSecond;
                }
                return (nSum % 10 == 0);

            return true;
        }

    public:
        CreditCard(string num, int exm, int exy)
        {
            number = num;
            expmo = exm;
            expyear = exy;
        }

        virtual bool validate(int curmo, int cury, string code) = 0;
    
    virtual ~CreditCard() {}
    
};

class Visa : public CreditCard
{
    public:
        Visa(string num, int m, int y) : CreditCard(num, m, y)
    {
        type = "Visa";
    }

        bool validate(int cm, int cy, string code)
        {
            int stored = expyear * 100 + expmo;     // 202211
            int curr = cy * 100 + cm;               // 202202

            return (curr <= stored) && number.length() == 16 && code.length() == 3 && number[0] == '4' && check_luhn();
        }
};





// MC   => 16 chars long, starts with a '5', code = length 3

class Mastercard : public CreditCard
{
    public:
        Mastercard(string num, int m, int y) : CreditCard(num, m, y)
    {
        type = "MasterCard";
    }

        bool validate(int cm, int cy, string code)
        {
            int stored = expyear * 100 + expmo;     // 202211
            int curr = cy * 100 + cm;               // 202202

            return (curr <= stored) && number.length() == 16 && code.length() == 3 && number[0] == '5' && check_luhn();
        }
};

  //AMEX => 15 chars long, starts with a '3', code = length 4

class Amex : public CreditCard
{
    public:
        Amex(string num, int m, int y) : CreditCard(num, m, y)
    {
        type = "AmericanExpress";
    }

        bool validate(int cm, int cy, string code)
        {
            int stored = expyear * 100 + expmo;     // 202211
            int curr = cy * 100 + cm;               // 202202

            return (curr <= stored) && number.length() == 15 && code.length() == 4 && number[0] == '3' && check_luhn();
        }
};



// Factory function to return child objects of CreditCard
CreditCard * create()
{
   string ccno;
   int ccmo, ccyr;

   cout << "Enter credit card number: ";
   cin >> ccno;

   cout << "Enter card exp month and year ";
   cin >> ccmo >> ccyr;

   if (ccno[0] == '4')
   {
       return new Visa(ccno, ccmo, ccyr);
   }
   else if (ccno[0] == '3')    // Amex
   {
       //return NULL;
       // Comment out return statement above
       // Uncomment next line
        return new Amex(ccno, ccmo, ccyr);
   }
   else if (ccno[0] == '5')    // Mastercard
   {
       //return NULL;
       // Comment out return statement above
       // Uncomment next line
        return new Mastercard(ccno, ccmo, ccyr);
   }
   else
       return NULL;
}

int main()
{
    int valmo = 2, valyear = 2024;  // this represents the current month and year
    string valcode;

    CreditCard * cc = create();

    if (cc != NULL)
    {
        cout << "Enter validation code: ";
        cin >> valcode;

        // Polymorphic call to validate function
        // The correct validate function is called regardless of
        // which child CreditCard object has been created
        if (cc->validate(valmo, valyear, valcode))
        {
            cout << "Approved" << endl;
        }
        else
        {
            cout << "Declined" << endl;
        }
    }
    else
        cout << "Invalid credit card" << endl;

    delete cc;

    return 0;
}



