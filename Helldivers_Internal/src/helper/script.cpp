#include "script.h"

std::string script::load()
{
	std::string path = "C:\\Users\\codak\\source\\repos\\Helldivers_Internal\\Helldivers_Internal\\src\\scripts";
	std::string scriptName = "debug.lua";

	path = (path + "\\" + scriptName);
	std::cout << path << std::endl;

	std::ifstream inputFile(path);
	if (!inputFile.is_open())
		throw std::runtime_error("[!] script::load failed");
	
	std::string line;
	std::string loadedScript = "";
	while (std::getline(inputFile, line))
	{
		loadedScript += line + '\n';
	}

	return loadedScript;
}