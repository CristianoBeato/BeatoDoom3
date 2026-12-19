
#pragma once 

template <typename __type__>
class crStaticPointer 
{
public:
    crStaticPointer( __type__* in_Element ) : m_element_( in_Element ) 
    {
    }

    __type__* operator&( void ) 
    { 
        return element_; 
    }

    ~crStaticPointer( void ) 
    {
        if (m_element) 
        {
            Mem_Free( m_element );
            m_element = nullptr;
        }
    }

private:
    __type__* m_element;
};
