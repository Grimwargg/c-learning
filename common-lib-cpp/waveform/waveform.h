#include <vector>

namespace tdwfm
{
    template <typename T>
    class Waveform
    {
        std::vector<T> m_data{};
        double m_dt{1.0};
        double m_t0{0.0};

        public:
        //returns the duration of the waveform in seconds
        double getDuration() const;
        void push_back_data(T data);
        T& operator[](size_t indx);
        
    };
}