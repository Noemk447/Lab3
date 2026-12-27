#include <cassert>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr std::size_t kMaxTotalRecords{ 30 };
constexpr std::size_t kMaxNameBytes{ 60 };
constexpr int kMinServices{ 0 };
constexpr int kMaxServices{ 25 };
constexpr int kFilterThreshold{ 12 };

std::string trimSpaces(const std::string& text)
{
    const std::size_t first{ text.find_first_not_of(' ') };
    if (first == std::string::npos)
    {
        return "";
    }

    const std::size_t last{ text.find_last_not_of(' ') };
    return text.substr(first, last - first + 1);
}

bool addEquipment(
    std::vector<std::string>& names,
    std::vector<int>& services,
    const std::string& rawName,
    int serviceCount)
{
    assert(names.size() == services.size());
    const std::string name{ trimSpaces(rawName) };

    if (names.size() >= kMaxTotalRecords
        || name.empty() || name.size() > kMaxNameBytes
        || serviceCount < kMinServices || serviceCount > kMaxServices)
    {
        return false;
    }

    names.push_back(name);
    services.push_back(serviceCount);
    return true;
}

void printEquipment(
    const std::vector<std::string>& names,
    const std::vector<int>& services)
{
    if (names.empty())
    {
        std::cout << "Collection is empty.\n";
        return;
    }

    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        std::cout << i + 1 << ". " << names[i]
            << ": " << services[i] << " services\n";
    }
}

void searchEquipment(
    const std::vector<std::string>& names,
    const std::vector<int>& services,
    const std::string& rawQuery)
{
    const std::string query{ trimSpaces(rawQuery) };
    if (query.empty())
    {
        std::cout << "Search query must not be empty.\n";
        return;
    }

    bool found{ false };
    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        if (names[i].find(query) != std::string::npos)
        {
            std::cout << names[i]
                << ": " << services[i] << " services\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "No matches.\n";
    }
}

void filterEquipment(
    const std::vector<std::string>& names,
    const std::vector<int>& services,
    int threshold)
{
    if (threshold < kMinServices || threshold > kMaxServices)
    {
        std::cout << "Threshold must be in [" << kMinServices
            << "; " << kMaxServices << "].\n";
        return;
    }

    bool found{ false };
    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        if (services[i] >= threshold)
        {
            std::cout << names[i]
                << ": " << services[i] << " services\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "No equipment satisfies the condition.\n";
    }
}

void printStatistics(
    const std::vector<std::string>& names,
    const std::vector<int>& services)
{
    if (services.empty())
    {
        std::cout << "No data for statistics.\n";
        return;
    }

    long long sum{ 0 };
    std::size_t minIndex{ 0 };
    std::size_t maxIndex{ 0 };

    for (std::size_t i{ 0 }; i < services.size(); ++i)
    {
        sum += services[i];
        if (services[i] < services[minIndex])
        {
            minIndex = i;
        }
        if (services[i] > services[maxIndex])
        {
            maxIndex = i;
        }
    }

    const double average{ static_cast<double>(sum) / services.size() };

    std::cout << "Count: " << services.size() << '\n';
    std::cout << "Sum of services: " << sum << '\n';
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average services: " << average << '\n';
    std::cout << "Minimum: " << services[minIndex]
        << " (" << names[minIndex] << ")\n";
    std::cout << "Maximum: " << services[maxIndex]
        << " (" << names[maxIndex] << ")\n";
}

void sortEquipment(
    std::vector<std::string>& names,
    std::vector<int>& services)
{
    assert(names.size() == services.size());
    for (std::size_t i{ 0 }; i + 1 < services.size(); ++i)
    {
        std::size_t minIndex{ i };
        for (std::size_t j{ i + 1 }; j < services.size(); ++j)
        {
            if (services[j] < services[minIndex])
            {
                minIndex = j;
            }
        }
        if (minIndex != i)
        {
            std::swap(services[i], services[minIndex]);
            std::swap(names[i], names[minIndex]);
        }
    }
}

int main()
{
    std::vector<std::string> names{};
    std::vector<int> services{};

    if (!addEquipment(names, services, "printer a", 19)
        || !addEquipment(names, services, "scanner", 7)
        || !addEquipment(names, services, "printer b", 12))
    {
        std::cerr << "Invalid equipment data.\n";
        return 1;
    }

    std::cout << "=== All equipment ===\n";
    printEquipment(names, services);

    std::cout << "\n=== Search: 'printer' ===\n";
    searchEquipment(names, services, "printer");

    std::cout << "\n=== Services >= " << kFilterThreshold << " ===\n";
    filterEquipment(names, services, kFilterThreshold);

    std::cout << "\n=== Statistics ===\n";
    printStatistics(names, services);

    std::vector<std::string> sortedNames{ names };
    std::vector<int> sortedServices{ services };
    sortEquipment(sortedNames, sortedServices);

    std::cout << "\n=== Sorted copy (ascending) ===\n";
    printEquipment(sortedNames, sortedServices);
    return 0;
}
