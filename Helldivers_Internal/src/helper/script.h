#pragma once
#include <windows.h>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

#include "../../dependencies/luaJIT/lua.h"
#include "../../dependencies/luaJIT/lauxlib.h"
#include "../../dependencies/luaJIT/luaconf.h"

namespace script
{
	std::string load();
}