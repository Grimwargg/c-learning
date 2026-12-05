#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_set>

namespace tdalgo
{
    template <typename Iterator, typename T>
    int getNumberOfMatches(Iterator start, Iterator end, T element)
    {
        int noOfMatches{};
        Iterator temp = start;
        do
        {
            temp =  std::find(temp, end, element);
            if (temp != end)
            {
                ++noOfMatches;
                temp = std::next(temp, 1);
            } 
        } while (temp != end);
        return noOfMatches; 
    }

    template <typename Container> 
    void removeDuplicatesInPlace(Container& container) 
    {
        std::unordered_set<typename Container::value_type> seen;

        auto newEnd = std::remove_if
        (container.begin(), container.end(), [&seen](const auto& value)
        {
            if (seen.find(value) != seen.end()) return true;
            seen.insert(value);
            return false;
        }
        );

        container.erase(newEnd, container.end());
    }

     template <typename Container> 
    Container removeDuplicates(Container& container) 
    {
        //we will build a new container only with unique elements
        Container cont{};
        
        for(const auto& x : container)
        {
            if (std::find(cont.begin(), cont.end(), x) == cont.end())
            {
                //element not found in cont, add it
                cont.push_back(x);   
            }
        }
        return cont;
    }


}
