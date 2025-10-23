#include "ArrayList.h"

int main()
{
    KArrayList<int> *arrayListInst = nullptr;
    KArrayList<int> *arrayListInst_1 = nullptr;

    try
    {
        arrayListInst = new KArrayList<int>();

        for( int i = 0; i<(10); ++i )
        {
            arrayListInst->push_back( i + 1 );
        }

        for( int i = 0; i<( arrayListInst->size() ); ++i )
        {
            std::cout << arrayListInst->get( i ) << " ";
        }
        std::cout << endl;

        arrayListInst->pop_back();

        for( int i = 0; i<( arrayListInst->size() ); ++i )
        {
            std::cout << arrayListInst->get( i ) << " ";
        }
        std::cout << endl;

        arrayListInst->set( 2, 100 );

        for( int i = 0; i<( arrayListInst->size() ); ++i )
        {
            std::cout << arrayListInst->get( i ) << " ";
        }
        std::cout << endl;

        arrayListInst->remove( 2 );

        for( int i = 0; i<( arrayListInst->size() ); ++i )
        {
            std::cout << arrayListInst->get( i ) << " ";
        }
        std::cout << endl;

        std::cout << "front: " << arrayListInst->front() << std::endl;
        std::cout << "back: " << arrayListInst->back() << std::endl;
        
        arrayListInst_1 = new KArrayList<int>();

        for( int i = 500; i<(510); ++i )
        {
            arrayListInst_1->push_back( i + 1 );
        }

        std::cout << std::endl;
        std::cout << "arrayListInst_1" << endl;
        for( int i = 0; i<( arrayListInst_1->size() ); ++i )
        {
            std::cout << arrayListInst_1->get( i ) << " ";
        }
        std::cout << endl;

        arrayListInst->extend(arrayListInst_1);

        std::cout << "arrayListInst->size(): " << arrayListInst->size() << endl;
        for( int i = 0; i<( arrayListInst->size() ); ++i )
        {
            std::cout << arrayListInst->get( i ) << " ";
        }
        std::cout << endl;

        if( arrayListInst != nullptr )
        {
            delete arrayListInst;
            arrayListInst = nullptr;
        }
        if( arrayListInst_1 != nullptr )
        {
            delete arrayListInst_1;
            arrayListInst_1 = nullptr;
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        if( arrayListInst != nullptr )
        {
            delete arrayListInst;
            arrayListInst = nullptr;
        }
        if( arrayListInst_1 != nullptr )
        {
            delete arrayListInst_1;
            arrayListInst_1 = nullptr;
        }
    }
    


    return 0;
}