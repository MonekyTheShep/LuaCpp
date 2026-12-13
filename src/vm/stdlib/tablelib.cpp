#include "vm/stdlib/tablelib.h"

#include <array>
#include <cstddef>
#include <memory>
#include <span>

#include "vm/stdlib/library.h"
#include "vm/types/value.h"
#include "vm/vm.h"
#include "vm/types/luatable.h"

int TableLib::pack(VM &vm, std::span<Value> args)
{
    LuaTableHandle table = std::make_shared<LuaTable>();
    double index = 1.0;
    for (const auto &arg : args)
    {
        table->set(vm, index++, arg);
    }

    table->set(vm,  "n", static_cast<double>(args.size()));
                 
    vm.push(table);         
    return 1;
}

int TableLib::unpack(VM &vm, std::span<Value> args)
{
    auto table = vm.argEnsure<LuaTableHandle>(args, 0, "table value");

    auto start = vm.argOpt<double>(args, 1, 1.0, "number value");
    auto stop = vm.argOpt<double>(args, 2, vm.length(table), "number value");

    if (start > stop) return 0; // Prevent start from being greater than start.

    int n = static_cast<int>(stop - start) + 1; 
    while (start <= stop)
    {
        vm.push(table->get(vm, start++));
    }        

    return n;
}

std::array<Library::Method, 2> TableLib::methods
{{
    {"pack",  &pack},
    {"unpack",  &unpack},
}};
        
LuaTableHandle TableLib::openLibrary(VMGlobal &vmGlobal) 
{
    LuaTableHandle luaTable = std::make_shared<LuaTable>();
    setLibraryFunctions(vmGlobal, methods, luaTable);
    return luaTable;
}
