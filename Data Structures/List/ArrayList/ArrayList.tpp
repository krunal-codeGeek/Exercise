

template<typename T>
KArrayList<T>::KArrayList()
{       
        this->m_Size = 0;
        this->m_Capacity = 0;
        this->m_ArrayListInst = nullptr;
        std::cout << "KArrayList<T>::KArrayList()" << endl;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
KArrayList<T>::KArrayList( const int& ArrayListSize )
{
        this->m_Size = 0;
        this->m_Capacity = ( ArrayListSize * 2 );
        this->m_ArrayListInst = new T[ this->m_Capacity ];
        std::cout << "KArrayList<T>::KArrayList( const T& ArrayListInst )" << endl;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
KArrayList<T>::KArrayList( const KArrayList<T>& ArrayListInst )
{
        this->m_ArrayListInst = ArrayListInst.m_ArrayListInst;
        std::cout << "KArrayList<T>::KArrayList( const KArrayList<T>& ArrayListInst )" << endl;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
KArrayList<T>& KArrayList<T>::operator=( const KArrayList<T>& ArrayListInst )
{
        if( this != ArrayListInst )
        {
                this->m_ArrayListInst = ArrayListInst;
        }
        std::cout << "KArrayList<T>& KArrayList<T>::operator=( const KArrayList<T>& ArrayListInst )" << endl;
        return *this;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
KArrayList<T>::KArrayList( KArrayList<T>&& ArrayListInst ) noexcept
{
        this->m_ArrayListInst = std::move( ArrayListInst.m_ArrayListInst );
        
        ArrayListInst.deallocateMemory();
        std::cout << "KArrayList<T>::KArrayList( KArrayList<T>&& ArrayListInst ) noexcept" << endl;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
KArrayList<T>& KArrayList<T>::operator=( KArrayList<T>&& ArrayListInst ) noexcept
{
        if( this != ArrayListInst.m_ArrayListInst )
        {
                this->m_ArrayListInst = std::move( ArrayListInst.m_ArrayListInst );
                ArrayListInst.deallocateMemory();
        }
        std::cout << "KArrayList<T>& KArrayList<T>::operator=( KArrayList<T>&& ArrayListInst ) noexcept" << endl;
        return *this;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
KArrayList<T>::~KArrayList()
{
        this->m_Size = 0;
        this->m_Capacity = 0;
        this->deallocateMemory();
        std::cout << "KArrayList<T>::~KArrayList()" << endl;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
bool KArrayList<T>::allocateMemory()
{
        bool l_Ret = true;

        try
        {
                if( this->deallocateMemory() )
                {
                        this->m_ArrayListInst = new T[ this->m_Capacity ];
                }
                l_Ret = true;
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
                l_Ret = false;
        }
        
        return l_Ret;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
bool KArrayList<T>::deallocateMemory()
{
        bool l_Ret = true;

        try
        {
                if( this->m_ArrayListInst != nullptr )
                {
                        delete[] this->m_ArrayListInst;
                        this->m_ArrayListInst = nullptr;
                }
                l_Ret = true;
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
                l_Ret = false;
        }
        
        return l_Ret;
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
bool KArrayList<T>::reAllocateMemoryWithData()
{
        bool l_Ret = true;
        try
        {
                T *l_ArrayListInst = new T[ this->m_Size ];
                for( long int i=0; i<( this->m_Size ); ++i )
                {
                        l_ArrayListInst[i] = this->m_ArrayListInst[i];
                }

                this->allocateMemory();

                for( long int i=0; i<( this->m_Size ); ++i )
                {
                        this->m_ArrayListInst[i] = l_ArrayListInst[i];
                }
                
                delete[] l_ArrayListInst;
                l_ArrayListInst = nullptr;
                l_Ret = true;
        }
        catch(const std::exception& e)
        {
                l_Ret = false;
                std::cerr << e.what() << '\n';
        }
        
        return l_Ret;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::push_back( T value)
{
        std::cout << endl;
        std::cout << "I push_back" << endl;
        try
        {
                std::cout << "this->m_Size: " << this->m_Size << endl;
                std::cout << "this->m_Capacity: " << this->m_Capacity << endl;
                if( this->m_Size >= this->m_Capacity )
                {
                        if( this->m_Capacity == 0 )
                        {
                                this->m_Capacity = 1;
                        }
                        this->m_Capacity *= 2;
                        this->reAllocateMemoryWithData();
                }

                this->m_ArrayListInst[ ++this->m_Size - 1 ] = value;
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        std::cout << "O push_back" << endl;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::insert( int index, T value )
{
        try
        {
                if( this->m_Size >= this->m_Capacity )
                {
                        this->m_Capacity *= 2;
                        this->reAllocateMemoryWithData();
                }

                if( index <= this->m_Size )
                {
                        for( long int i = ( this->m_Size - 1 ); i>( index - 1 ); --i )
                        {
                                this->m_ArrayListInst[ i+1 ] = this->m_ArrayListInst[ i ];
                        }
                        ++this->m_Sizel;
                        this->m_ArrayListInst[ ( index - 1 ) ] = value;
                }else if( index > this->m_Size )
                {
                        this->m_ArrayListInst[ ++this->m_Size - 1 ] = value;
                }
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::extend( KArrayList<T>* ArrayListInst )
{
        try
        {
                if( ( this->m_Size + ArrayListInst->m_Size ) >= this->m_Capacity )
                {
                        this->m_Capacity += ArrayListInst->m_Size;
                        this->reAllocateMemoryWithData();
                }        

                for( long int i = 0; i < (ArrayListInst->m_Size); ++i )
                {
                        this->m_ArrayListInst[ ++this->m_Size - 1 ] = ArrayListInst->m_ArrayListInst[i];
                }
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
T KArrayList<T>::pop_back()
{
        T       l_Value;
        try
        {
                l_Value = this->m_ArrayListInst[ this->m_Size - 1 ];       
                --this->m_Size;
                this->shrink_to_fit();
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
        return l_Value;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::remove( int index )
{
        try
        {
                for( long int i = ( index - 1); i < ( this->m_Size - 1 ); i++ )
                {
                        this->m_ArrayListInst[ i ] = this->m_ArrayListInst[ i + 1 ];
                }
                --this->m_Size;
                this->shrink_to_fit();
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::clear()
{
        try
        {
                this->m_Size = 0;
                this->m_Capacity = 0;
                this->deallocateMemory();
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
T KArrayList<T>::get( int index )
{

        try
        {
                if( index < this->m_Size )
                {
                        return this->m_ArrayListInst[ index ];
                }else{
                        return 0;
                }

        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::set( int index, T value )
{
        try
        {
                if( index < this->m_Size )
                {
                        this->m_ArrayListInst[ index - 1 ] = value;
                }

        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }

}
//---------------------------------------------------------------------------------------------------------

template<typename T>
T KArrayList<T>::front()
{
        try
        {
                if( this->m_Size > 1 )
                {
                        return this->m_ArrayListInst[ this->m_Size - 1 ];        
                }else{
                        return 0;
                }

        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
T KArrayList<T>::back()
{
        try
        {
                if( this->m_Size > 1 )
                {
                        return this->m_ArrayListInst[ 0 ];        
                }else{
                        return 0;
                }

        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }

}
//---------------------------------------------------------------------------------------------------------

template<typename T>
long int KArrayList<T>::size()
{
        return this->m_Size;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
long int KArrayList<T>::capacity()
{
        return this->m_Capacity;
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::reserve( int reserveCapacity )
{
        try
        {
                this->m_Capacity = reserveCapacity;
                this->allocateMemory();
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

template<typename T>
void KArrayList<T>::shrink_to_fit()
{
        try
        {
                this->m_Capacity = this->m_Size;
                this->reAllocateMemoryWithData();
        }
        catch(const std::exception& e)
        {
                std::cerr << e.what() << '\n';
        }
        
}
//---------------------------------------------------------------------------------------------------------

