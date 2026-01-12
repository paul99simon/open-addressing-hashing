#pragma once

#include "concepts/CuckooInsertStrategyConcept.hpp"
#include "tables/CuckooTable.hpp"



struct CuckooRandomWalkInsert
{
    private:
    
    public:
    template<typename Table>
        requires requires { typename Table::Access; typename Table::entry_type; } &&        
                    CuckooInsertStrategyConcept<CuckooRandomWalkInsert, Table>
    static size_t insert(Table::Access access, Table::entry_type& entry)
    {
        return 0;
    }
};
