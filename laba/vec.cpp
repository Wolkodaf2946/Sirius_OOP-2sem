#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <iomanip>

bool ReadNumbers(std::vector<double> &numbers)
{
    std::string line;
    if (!std::getline(std::cin, line))
    {
        return false;
    }

    if (line.empty()) return true;

    std::stringstream ss(line);
    double val;
    
    while (ss >> val)
    {
        numbers.push_back(val);
    }

    if (!ss.eof() && ss.fail())
    {
        return false;
    }
    return true;
}

void ProcessNumbers(std::vector<double> &numbers)
{
    if (numbers.empty())
        return;

    std::vector<double> temp = numbers;
    size_t n = temp.size();
    double median = 0.0;

    if (n % 2 != 0)
    {
        std::nth_element(temp.begin(), temp.begin() + n / 2, temp.end());
        median = temp[n / 2];
    }
    else
    {
        std::nth_element(temp.begin(), temp.begin() + n / 2, temp.end());
        std::nth_element(temp.begin(), temp.begin() + (n / 2 - 1), temp.begin() + n / 2);
        median = (temp[n / 2] + temp[n / 2 - 1]) / 2.0;
    }

    std::transform(numbers.begin(), numbers.end(), numbers.begin(),
                   [median](double x)
                   { return x - median; });
}

void PrintSortedNumbers(std::vector<double> numbers)
{
    std::sort(numbers.begin(), numbers.end());
    std::cout << std::fixed << std::setprecision(3);
    for (size_t i = 0; i < numbers.size(); ++i)
    {
        std::cout << numbers[i] << (i == numbers.size() - 1 ? "" : " ");
    }
    std::cout << "\n";
}

int main()
{
    std::vector<double> numbers;
    if (!ReadNumbers(numbers))
    {
        std::cout << "ERROR\n";
        return 0;
    }
    ProcessNumbers(numbers);
    PrintSortedNumbers(numbers);
    return 0;
}