#define pi 3.14159265

namespace tdmath
{
    template <typename T>
    T degToRad(T deg)
    {
        return (deg / 180) * pi;
    }
    
    template <typename T>
    T radToDeg(T rad)
    {
        return (rad / pi) * 180;
    }

    
}