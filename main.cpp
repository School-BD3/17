#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

double getPositiveProbability(int index)
{
    double value;

    while (true)
    {
        cout << "Enter probability p[" << index << "]: ";

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (value < 0.0 || value > 1.0)
        {
            cout << "Probability must be between 0 and 1.\n";
            continue;
        }

        return value;
    }
}

double getNumber(int index)
{
    double value;

    while (true)
    {
        cout << "Enter x[" << index << "]: ";

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        return value;
    }
}

int getSize()
{
    int n;

    while (true)
    {
        cout << "Enter number of values: ";

        if (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (n <= 0 || n > 100)
        {
            cout << "Number must be between 1 and 100.\n";
            continue;
        }

        return n;
    }
}

int main()
{
    cout << fixed << setprecision(6);

    int n = getSize();

    vector<double> x(n);
    vector<double> p(n);

    cout << "\n--- Input Data ---\n";

    for (int i = 0; i < n; i++)
    {
        x[i] = getNumber(i);
    }

    double probabilitySum = 0.0;

    for (int i = 0; i < n; i++)
    {
        p[i] = getPositiveProbability(i);
        probabilitySum += p[i];
    }

    if (fabs(probabilitySum - 1.0) > 0.000001)
    {
        cout << "\nError: Sum of probabilities must equal 1.\n";
        cout << "Current sum = " << probabilitySum << endl;
        return 1;
    }

    double expectedValue = 0.0;

    for (int i = 0; i < n; i++)
    {
        expectedValue += x[i] * p[i];
    }

    double secondMoment = 0.0;

    for (int i = 0; i < n; i++)
    {
        secondMoment += x[i] * x[i] * p[i];
    }

    double variance = secondMoment - (expectedValue * expectedValue);

    if (variance < 0)
    {
        variance = 0;
    }

    double standardDeviation = sqrt(variance);

    cout << "\n--- Results ---\n";

    cout << "Expected value: " << expectedValue << endl;
    cout << "Variance: " << variance << endl;
    cout << "Standard deviation: " << standardDeviation << endl;

    return 0;
}