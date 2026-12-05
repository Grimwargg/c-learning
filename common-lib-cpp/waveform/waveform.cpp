#include "waveform.h"
namespace tdwfm
{
    template<class T> double tdwfm::Waveform<T>::getDuration() const
    {
        return static_cast<double>(m_data.size()) * m_dt;
    }

    template<class T> void tdwfm::Waveform<T>::push_back_data(T data)
    {
        m_data.push_back(data);
    }

    template<class T> T& tdwfm::Waveform<T>::operator[](size_t indx)
    {
        return m_data[indx];
    }
    

}