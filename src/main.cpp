// // Задача 3. Задано текстові файли dat_X_1_1.dat, dat_X1_00.dat та dat_X00_1.dat , які містить
// // інформацію таблиця 1, таблиця 2 та таблиця 3 відповідно, та змінні x, y та z, які вводяться із
// // стандартного потоку введення. Обчислити значення функції fun(x,y,z), яка знаходиться за
// // алгоритмами у порядку пріоритету.

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <sstream>
#include <utility>
using namespace std;

// Exception classes
class ErrorNoFile
{
    string str;

public:
    ErrorNoFile(string s) : str(s) {}
    void Message() { cout << "ErrorNoFile " << str << endl; }
};

class ErrorRrz
{
public:
    void Message() { cout << "ErrorRrz" << endl; }
};

class ErrorKrn
{
public:
    void Message() { cout << "ErrorKrn" << endl; }
};

class ErrorKrn4 : public ErrorKrn
{
public:
    void Message() { cout << "ErrorKrn4" << endl; }
};

class ErrorRrz2 : public ErrorRrz
{
public:
    void Message() { cout << "ErrorRrz2" << endl; }
};

class ErrorRrz3 : public ErrorRrz
{
public:
    void Message() { cout << "ErrorRrz3" << endl; }
};

// Function declarations
double fun(double x, double y, double z) noexcept(false);
double Krn(double x, double y, double z) noexcept(false);
double Rrz(double x, double y, double z) noexcept(false);
double Qrz(double x, double y) noexcept(false);
double Srs(double x, double y, double z) noexcept(false);
double Srs1(double x, double y, double z) noexcept(false);
double Srz(double x, double y, double z) noexcept(false);
double T(double x) noexcept(false);
double U(double x) noexcept(false);

double Rrz1(double x, double y, double z) noexcept(false);
double Qrz1(double x, double y) noexcept(false);
double Srs11(double x, double y, double z) noexcept(false);

double Rrz2(double x, double y, double z) noexcept(false);
double Qrz2(double x, double y) noexcept(false);
double Srs2(double x, double y, double z) noexcept(false);

double Krn3(double x, double y, double z) noexcept(false);
double Rrz3(double x, double y, double z) noexcept(false);
double Qrz3(double x, double y) noexcept(false);
double Srs3(double x, double y, double z) noexcept(false);

// Simplified function to get T and U values from file
// Returns interpolated values if exact match not found
pair<double, double> getTandU(const string &filename, double targetX)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        throw ErrorNoFile("Cannot open file: " + filename);
    }

    string line;
    double prevX = 0, prevT = 0, prevU = 0;
    bool hasPrevious = false;

    while (getline(file, line))
    {
        // cout << line << endl;
        istringstream iss(line);
        double x, T, U;

        if (iss >> x >> T >> U)
        {
            if (abs(x - targetX) < 1e-9)
            {
                file.close();
                return {T, U};
            }
            if (hasPrevious && x > targetX)
            {
                double ratio = (targetX - prevX) / (x - prevX);
                double interpT = prevT + (T - prevT) * ratio;
                double interpU = prevU + (U - prevU) * ratio;
                // cout << "Interpolated: " << interpT << " " << interpU << endl;
                file.close();
                return {interpT, interpU};
            }

            prevX = x;
            prevT = T;
            prevU = U;
            hasPrevious = true;
        }
    }

    file.close();
    throw ErrorNoFile("No match found for x = " + to_string(targetX) + " in file: " + filename);
}

// Get T value from appropriate file
double T(double x) noexcept(false)
{
    string filename;
    double x_temp = x;

    if (abs(x) <= 1)
    {
        filename = "dat_X_1_1.dat";
    }
    else if (x < -1)
    {
        filename = "dat_X1_00.dat";
        x_temp = -1 / x;
    }
    else // x > 1
    {
        filename = "dat_X00_1.dat";
        x_temp = -1 / x;
    }

    auto [T_val, U_val] = getTandU(filename, x_temp);
    return T_val;
}

// Get U value from appropriate file
double U(double x) noexcept(false)
{
    string filename;
    double x_temp = x;

    if (abs(x) <= 1)
    {
        filename = "dat_X_1_1.dat";
    }
    else if (x < -1)
    {
        filename = "dat_X1_00.dat";
        x_temp = -1 / x;
    }
    else // x > 1
    {
        filename = "dat_X00_1.dat";
        x_temp = -1 / x;
    }

    auto [T_val, U_val] = getTandU(filename, x_temp);
    return U_val;
}

double Srz(double x, double y, double z) noexcept(false)
{
    if (x > y)
    {
        return T(x) + U(z);
    }
    else
    {
        return T(y) + U(y);
    }
}

double Srs(double x, double y, double z) noexcept(false)
{
    if (z > y)
    {
        if (z * z + x * y <= 0)
        {
            throw ErrorRrz2();
        }
        return Srz(x, y, z) + y * sqrt(z * z + x * y);
    }
    else
    {
        if (x * x + z * y <= 0)
        {
            throw ErrorRrz3();
        }
        return y + Srz(z, x, y) * sqrt(x * x + z * y);
    }
}

double Srs1(double x, double y, double z) noexcept(false)
{
    if (z > y)
    {
        if (z * z + x * y <= 1)
        {
            throw ErrorRrz2();
        }
        return Srz(x, y, z) + y * log10(z * z + x * y);
    }
    else
    {
        if (x * x + z * y <= 1)
        {
            throw ErrorKrn4();
        }
        return y + Srz(z, x, y) * sqrt(x * x + z * y);
    }
}

double Qrz(double x, double y) noexcept(false)
{
    if (abs(x) < 1)
    {
        return x * Srs(x, y, x);
    }
    else
    {
        return y * Srs1(y, x, y);
    }
}

double Rrz(double x, double y, double z) noexcept(false)
{
    if (x > y)
    {
        return x * z * Qrz(y, z) - x;
    }
    else
    {
        return x * y * Qrz(x, y) + y;
    }
}

double Srs11(double x, double y, double z) noexcept(false)
{
    if (z > y)
    {
        return Srz(x, y, z) + 1.44 * y * z;
    }
    else
    {
        return y + 1.44 * Srz(z, x, y);
    }
}

double Qrz1(double x, double y) noexcept(false)
{
    if (abs(y) < 1)
    {
        return x * Srs11(x, y, x);
    }
    else
    {
        return y * Srs11(y, x, y);
    }
}

double Rrz1(double x, double y, double z) noexcept(false)
{
    if (x > y)
    {
        return x * y * Qrz1(y, z);
    }
    else
    {
        return x * z * Qrz1(x, y);
    }
}

double Srs2(double x, double y, double z) noexcept(false)
{
    if (z > y)
    {
        return Srz(x, y, z) + y * x;
    }
    else
    {
        return y * z + Srz(z, x, y);
    }
}

double Qrz2(double x, double y) noexcept(false)
{
    if (abs(x) < 1)
    {
        return x * Srs2(x, y, x);
    }
    else
    {
        return y * Srs2(y, x, y);
    }
}

double Rrz2(double x, double y, double z) noexcept(false)
{
    if (x > y)
    {
        return x * y * Qrz2(y, z);
    }
    else
    {
        return y * z * Qrz2(x, y);
    }
}

double Srs3(double x, double y, double z) noexcept(false)
{
    if (z > y)
    {
        return Srz(x, y, z) + y * x;
    }
    else
    {
        return y * z + Srz(z, x, y);
    }
}

double Qrz3(double x, double y) noexcept(false)
{
    if (abs(x) < 1)
    {
        return x * Srs3(x, y, x);
    }
    else
    {
        return x * Srs3(y, x, y);
    }
}

double Rrz3(double x, double y, double z) noexcept(false)
{
    if (x > y)
    {
        return y * Qrz3(y, z);
    }
    else
    {
        return z * Qrz3(x, y);
    }
}

double Krn3(double x, double y, double z) noexcept(false)
{
    return 83.1389 * Rrz3(x, y, z) + 4.838 * Rrz3(x, y, z);
}

double Krn(double x, double y, double z) noexcept(false)
{
    try
    {
        return 73.1389 * Rrz(x, y, y) + 14.838 * Rrz(x - y, z, y);
    }
    catch (ErrorRrz2 &e)
    {
        e.Message();
        return 73.1389 * Rrz1(x, y, y) + 14.838 * Rrz1(x - y, z, y);
    }
    catch (ErrorRrz3 &e)
    {
        e.Message();
        return 73.1389 * Rrz3(x, y, y) + 14.838 * Rrz3(x - y, z, y);
    }
}

double fun(double x, double y, double z) noexcept(false)
{
    try
    {
        return x * Krn(x, y, z) + y * Krn(x, z, y) - z * Krn(x, z, y);
    }
    catch (ErrorKrn4 &e)
    {
        e.Message();
        return x * Krn3(x, y, z) + y * Krn3(x, z, y) - z * Krn3(x, z, y);
    }
}

int main()
{
    double x, y, z, f;

    cout << "Input x y z: ";
    cin >> x >> y >> z;

    try
    {
        f = fun(x, y, z);
    }
    catch (ErrorNoFile &e)
    {
        e.Message();
        f = 4.349 * x * z + 23.33 * y - 2.348 * x * y * z;
    }

    cout << "\nfun = " << f << endl;

    return 0;
}