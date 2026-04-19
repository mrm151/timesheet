//
// PAL.hpp
// Intended to be an abstraction layer for the platform (operating system)
// OSAL doesn't sound as catchy...
//


class IKeysPAL
{
    public:

        virtual bool IsKeyPressed() = 0;
};




class WindowsKeys: public IKeysPAL