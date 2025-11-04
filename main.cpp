#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

bool parse_decimal(string str, string &whole, string &frac, bool &neg)
{
    int i = 0;

    neg = false;
    if (str[i] == '+')
    {
        i++;
    }
    else if (str[i] == '-')
    {
        neg = true;
        i++;
    }

    int start = i;
    bool decimal = false;
    while (i < str.length())
    {
        if (i != 0 && str[i] == '.')
        {
            if (i == str.length() - 1)
            {
                cerr << "error: expected digit after '.'" << endl;
                return false;
            }

            whole = str.substr(start, i - start);
            start = ++i;
            decimal = true;
        }

        if (str[i] < '0' || str[i] > '9')
        {
            cerr << "error: expected digit, found '" << str[i] << "'" << endl;
            return false;
        }

        i++;
    }

    if (decimal)
    {
        frac = str.substr(start);
    }
    else
    {
        whole = str.substr(start);
        frac = "0";
    }

    return true;
}

string string_add(string a, string b)
{
    string result = "";

    int carry = 0;
    for (int i = a.length() - 1; i >= 0; i--)
    {
        int digit_a = a[i] - '0';
        int digit_b = b[i] - '0';

        int sum = digit_a + digit_b + carry;
        carry = sum / 10;
        sum %= 10;

        result.insert(0, to_string(sum));
    }

    if (carry != 0)
        result.insert(0, to_string(carry));

    return result;
}

string string_subtract(string a, string b)
{
    string result = "";

    int borrow = 0;
    for (int i = a.length() - 1; i >= 0; i--)
    {
        int digit_a = a[i] - '0';
        int digit_b = b[i] - '0';

        int sum = digit_a - digit_b - borrow;
        if (sum < 0)
        {
            sum += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        result.insert(0, to_string(sum));
    }

    return result;
}

string pad_left(string s, int n)
{
    while (s.length() < n)
        s.insert(0, "0");

    return s;
}

string pad_right(string s, int n)
{
    while (s.length() < n)
        s += "0";

    return s;
}

bool decimal_sum(string a, string b, string &result)
{
    string a_whole, a_frac;
    string b_whole, b_frac;
    bool a_neg, b_neg;

    if (!parse_decimal(a, a_whole, a_frac, a_neg) || !parse_decimal(b, b_whole, b_frac, b_neg))
    {
        cerr << "error: could not sum decimals due to parsing error" << endl;
        return false;
    }

    int whole_len = max(a_whole.length(), b_whole.length());
    int frac_len = max(a_frac.length(), b_frac.length());

    string a_pad = pad_left(a_whole, whole_len) + pad_right(a_frac, frac_len);
    string b_pad = pad_left(b_whole, whole_len) + pad_right(b_frac, frac_len);

    if (a_neg == b_neg)
        result = string_add(a_pad, b_pad);
    else if (a_pad > b_pad)
        result = string_subtract(a_pad, b_pad);
    else
        result = string_subtract(b_pad, a_pad);

    result.insert(result.length() - frac_len, ".");

    while (result[0] == '0' && result[1] != '.')
        result.erase(0, 1);

    while (result[result.length() - 1] == '0' && result[result.length() - 2] != '.')
        result.pop_back();

    if (a_neg && b_neg ||
        a_pad > b_pad && a_neg ||
        b_pad > a_pad && b_neg)
        result.insert(0, "-");

    return true;
}

int main()
{
    cout << "file name: ";

    string file_name;
    cin >> file_name;

    ifstream file(file_name);
    if (!file.is_open())
    {
        cerr << "error: cannot open file" << endl;
        return 1;
    }

    while (!file.eof())
    {
        string a, b;
        file >> a;
        file >> b;

        string result;
        if (decimal_sum(a, b, result))
            cout << a << " + " << b << " = " << result << endl;
    }

    return 0;
}