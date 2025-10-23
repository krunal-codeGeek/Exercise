
#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include <iostream>
#include <utility>

using namespace std;

template<typename T>
class KArrayList
{

    private:
        T                           *m_ArrayListInst;
        long int                    m_Size;
        long int                    m_Capacity;

        bool allocateMemory();
        bool reAllocateMemoryWithData();
        bool deallocateMemory();
    public:
        KArrayList();
        KArrayList( const int& ArrayListSize );
        KArrayList( const KArrayList& ArrayListInst );
        KArrayList& operator= ( const KArrayList& ArrayListInst );
        KArrayList( KArrayList&& ArrayListInst ) noexcept;
        KArrayList& operator= ( KArrayList&& ArrayListInst ) noexcept;
        ~KArrayList();

        void push_back( T value);
        void insert( int index, T value );
        void extend( KArrayList<T>* ArrayListInst );

        T pop_back();
        void remove( int index );
        void clear();

        T get( int index );
        void set( int index, T value );
        T front();
        T back();
        long int size();
        long int capacity();

        void reserve( int reserveCapacity );
        void shrink_to_fit();

};

#include "ArrayList.tpp"

#endif

