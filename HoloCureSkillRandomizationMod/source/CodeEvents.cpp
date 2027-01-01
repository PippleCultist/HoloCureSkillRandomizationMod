#include "CommonFunctions.h"
#include "CodeEvents.h"
#include "nlohmann/json.hpp"
#include <fstream>
#include <random>
#include <chrono>

struct charRandoDataStruct
{
	RValue attackID;
	int attackIcon;
	RValue attack;
	RValue attackDesc;
	int specIcon;
	RValue specID;
	int specCD;
	RValue specName;
	RValue specDesc;
	std::string skillArr[3];
	RValue onCreate;
	RValue sprites;
};

struct charData
{
	std::string mainWeaponCharName;
	std::string skillOneName;
	std::string skillTwoName;
	std::string skillThreeName;
	std::string specialCharName;
};

void from_json(const nlohmann::json& inputJson, charData& outputCharData);
void to_json(nlohmann::json& outputJson, const charData& inputCharData);

int findFirstIndexOf(std::vector<std::string>& list, const char* find)
{
	for (int i = 0; i < list.size(); i++)
	{
		if (list[i].compare(find) == 0)
		{
			return i;
		}
	}
	return -1;
}

void removeFirstIndexOf(std::vector<std::string>& list, const char* find)
{
	for (int i = 0; i < list.size(); i++)
	{
		if (list[i].compare(find) == 0)
		{
			list.erase(list.begin() + i);
			return;
		}
	}
}

void CharacterDataCreateAfter(std::tuple<CInstance*, CInstance*, CCode*, int, RValue*>& Args)
{
	const int numHoloMem = 47;
	CreateDirectoryA("ModData", NULL);
	CreateDirectoryA("ModData/SkillRandomizationMod", NULL);

	std::unordered_map<std::string, charData> charDataMap;
	RValue characterData = g_ModuleInterface->CallBuiltin("variable_global_get", { "characterData" });
	RValue characterList = g_ModuleInterface->CallBuiltin("variable_global_get", { "characterList" });

	if (std::filesystem::exists("ModData/SkillRandomizationMod/SkillMapping.json"))
	{
		std::ifstream inFile;
		inFile.open("ModData/SkillRandomizationMod/SkillMapping.json");
		std::string skillMapStr = { std::istreambuf_iterator<char>(inFile), std::istreambuf_iterator<char>() };
		inFile.close();
		nlohmann::json inputData = nlohmann::json::parse(skillMapStr);
		charDataMap = inputData.template get<std::unordered_map<std::string, charData>>();
	}
	else
	{
		std::vector<std::string> charNameList;
		std::vector<std::string> origSkillNameList;
		std::vector<std::string> origSpecialNameList;

		std::vector<std::string> mainWeaponCharNameList;
		std::vector<std::string> unusedSummonList;

		for (int i = 0; i < numHoloMem; i++)
		{
			RValue curChar = characterList[i];
			std::string curCharName = curChar.ToString();
			mainWeaponCharNameList.push_back(curCharName);
			charNameList.push_back(curCharName);
			unusedSummonList.push_back(curCharName);
			origSpecialNameList.push_back(curCharName);
			
			RValue skillCharData = g_ModuleInterface->CallBuiltin("ds_map_find_value", { characterData, curChar });
			RValue skillArr = g_ModuleInterface->CallBuiltin("variable_struct_get_names", { getInstanceVariable(skillCharData, GML_perks) });
			origSkillNameList.push_back(skillArr[0].ToString());
			origSkillNameList.push_back(skillArr[1].ToString());
			origSkillNameList.push_back(skillArr[2].ToString());
		}

		std::shuffle(origSpecialNameList.begin(), origSpecialNameList.end(), std::default_random_engine(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count())));
		std::shuffle(origSkillNameList.begin(), origSkillNameList.end(), std::default_random_engine(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count())));
		std::shuffle(unusedSummonList.begin(), unusedSummonList.end(), std::default_random_engine(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count())));

		std::shuffle(mainWeaponCharNameList.begin(), mainWeaponCharNameList.end(), std::default_random_engine(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count())));
		
		// skill constraints

		std::vector<std::string> specialNameList(numHoloMem);
		std::vector<std::string> skillNameList(numHoloMem * 3);
		int risuMainWeaponIndex = findFirstIndexOf(mainWeaponCharNameList, "risu");

		if (risuMainWeaponIndex != -1)
		{
			skillNameList[risuMainWeaponIndex * 3 + 0] = "Deez";
			skillNameList[risuMainWeaponIndex * 3 + 1] = "DLC";
			removeFirstIndexOf(origSkillNameList, "Deez");
			removeFirstIndexOf(origSkillNameList, "DLC");
			removeFirstIndexOf(unusedSummonList, "risu");
		}

		int towaMainWeaponIndex = findFirstIndexOf(mainWeaponCharNameList, "towa");

		if (towaMainWeaponIndex != -1)
		{
			skillNameList[towaMainWeaponIndex * 3 + 0] = "DevilFamiliar";
			removeFirstIndexOf(origSkillNameList, "DevilFamiliar");
			removeFirstIndexOf(unusedSummonList, "towa");
		}

		int koroneMainWeaponIndex = findFirstIndexOf(mainWeaponCharNameList, "korone");

		if (koroneMainWeaponIndex != -1)
		{
			skillNameList[koroneMainWeaponIndex * 3 + 1] = "YubiYubi";
			removeFirstIndexOf(origSkillNameList, "YubiYubi");
		}

		int marineMainWeaponIndex = findFirstIndexOf(mainWeaponCharNameList, "marine");

		if (marineMainWeaponIndex != -1)
		{
			if (skillNameList[marineMainWeaponIndex * 3 + 1].empty())
			{
				skillNameList[marineMainWeaponIndex * 3 + 1] = "Lust";
			}
			else
			{
				skillNameList[marineMainWeaponIndex * 3 + 2] = "Lust";
			}
			removeFirstIndexOf(origSkillNameList, "Lust");
		}

		// summon skill constraints

		std::string bubbaCharName = unusedSummonList[unusedSummonList.size() - 1];
		int bubbaCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, bubbaCharName.c_str());
		if (bubbaCharNameIndex != -1)
		{
			skillNameList[bubbaCharNameIndex * 3 + 0] = "Bubba";
			removeFirstIndexOf(origSkillNameList, "Bubba");
			unusedSummonList.erase(unusedSummonList.begin() + unusedSummonList.size() - 1);
		}

		std::string ankimoCharName = unusedSummonList[unusedSummonList.size() - 1];
		int ankimoCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, ankimoCharName.c_str());
		if (ankimoCharNameIndex != -1)
		{
			skillNameList[ankimoCharNameIndex * 3 + 0] = "Ankimo";
			removeFirstIndexOf(origSkillNameList, "Ankimo");
			unusedSummonList.erase(unusedSummonList.begin() + unusedSummonList.size() - 1);
		}

		std::string friendCharName = unusedSummonList[unusedSummonList.size() - 1];
		int friendCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, friendCharName.c_str());
		if (friendCharNameIndex != -1)
		{
			skillNameList[friendCharNameIndex * 3 + 0] = "Friend";
			removeFirstIndexOf(origSkillNameList, "Friend");
			unusedSummonList.erase(unusedSummonList.begin() + unusedSummonList.size() - 1);
		}

		std::string garlicCharName = unusedSummonList[unusedSummonList.size() - 1];
		int garlicCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, garlicCharName.c_str());
		if (garlicCharNameIndex != -1)
		{
			skillNameList[garlicCharNameIndex * 3 + 0] = "Garlic";
			removeFirstIndexOf(origSkillNameList, "Garlic");
			unusedSummonList.erase(unusedSummonList.begin() + unusedSummonList.size() - 1);
		}

		std::string ancientOneCharName = unusedSummonList[unusedSummonList.size() - 1];
		int ancientOneCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, ancientOneCharName.c_str());
		if (ancientOneCharNameIndex != -1)
		{
			skillNameList[ancientOneCharNameIndex * 3 + 0] = "TheAncientOne";
			removeFirstIndexOf(origSkillNameList, "TheAncientOne");
			unusedSummonList.erase(unusedSummonList.begin() + unusedSummonList.size() - 1);
		}

		int origSkillPos = 0;
		for (int i = 0; i < skillNameList.size(); i++)
		{
			if (skillNameList[i].empty())
			{
				skillNameList[i] = origSkillNameList[origSkillPos];
				origSkillPos++;
			}
		}
		
		// special constraints

		int calliCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, "calli");
		if (calliCharNameIndex != -1)
		{
			specialNameList[calliCharNameIndex] = "calli";
			removeFirstIndexOf(origSpecialNameList, "calli");
		}

		int ameCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, "ame");
		if (ameCharNameIndex != -1)
		{
			specialNameList[ameCharNameIndex] = "ame";
			removeFirstIndexOf(origSpecialNameList, "ame");
		}

		int ayameCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, "ayame");
		if (ayameCharNameIndex != -1)
		{
			specialNameList[ayameCharNameIndex] = "ayame";
			removeFirstIndexOf(origSpecialNameList, "ayame");
		}

		int haatoCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, "haato");
		if (haatoCharNameIndex != -1)
		{
			specialNameList[haatoCharNameIndex] = "haato";
			removeFirstIndexOf(origSpecialNameList, "haato");
		}

		int koroneCharNameIndex = findFirstIndexOf(mainWeaponCharNameList, "korone");
		if (koroneCharNameIndex != -1)
		{
			specialNameList[koroneCharNameIndex] = "korone";
			removeFirstIndexOf(origSpecialNameList, "korone");
		}

		int origSpecialPos = 0;
		for (int i = 0; i < specialNameList.size(); i++)
		{
			if (specialNameList[i].empty())
			{
				specialNameList[i] = origSpecialNameList[origSpecialPos];
				origSpecialPos++;
			}
		}


		for (int i = 0; i < numHoloMem; i++)
		{
			charData curCharData;
			curCharData.mainWeaponCharName = mainWeaponCharNameList[i];
			curCharData.skillOneName = skillNameList[i * 3 + 0];
			curCharData.skillTwoName = skillNameList[i * 3 + 1];
			curCharData.skillThreeName = skillNameList[i * 3 + 2];
			curCharData.specialCharName = specialNameList[i];
			charDataMap[characterList[i].ToString()] = curCharData;
		}

		nlohmann::json outputJSON = charDataMap;
		std::string skillMapStr = outputJSON.dump(4);
		std::ofstream outFile;
		outFile.open("ModData/SkillRandomizationMod/SkillMapping.json");
		outFile << skillMapStr << "\n";
		outFile.close();
	}

	std::unordered_map<std::string, charRandoDataStruct> charRandoDataMap;
	for (auto& [curCharName, curCharData] : charDataMap)
	{
		charRandoDataStruct curCharRandoData;
		RValue charNameForMainWeapon = curCharData.mainWeaponCharName.c_str();
		RValue mainWeaponCharData = g_ModuleInterface->CallBuiltin("ds_map_find_value", { characterData, charNameForMainWeapon });
		curCharRandoData.attackID = getInstanceVariable(mainWeaponCharData, GML_attackID);
		curCharRandoData.attackIcon = getInstanceVariable(mainWeaponCharData, GML_attackIcon).ToInt32();
		curCharRandoData.attack = getInstanceVariable(mainWeaponCharData, GML_attack);
		curCharRandoData.attackDesc = getInstanceVariable(mainWeaponCharData, GML_attackDesc);
		curCharRandoData.onCreate = getInstanceVariable(mainWeaponCharData, GML_onCreate);

		RValue charNameForSpecial = curCharData.specialCharName.c_str();
		RValue specialCharData = g_ModuleInterface->CallBuiltin("ds_map_find_value", { characterData, charNameForSpecial });
		curCharRandoData.specID = getInstanceVariable(specialCharData, GML_specID);
		curCharRandoData.specIcon = getInstanceVariable(specialCharData, GML_specIcon).ToInt32();
		curCharRandoData.specCD = getInstanceVariable(specialCharData, GML_specCD).ToInt32();
		curCharRandoData.specName = getInstanceVariable(specialCharData, GML_specName);
		curCharRandoData.specDesc = getInstanceVariable(specialCharData, GML_specDesc);
		curCharRandoData.sprites = getInstanceVariable(specialCharData, GML_sprites);

		curCharRandoData.skillArr[0] = curCharData.skillOneName;
		curCharRandoData.skillArr[1] = curCharData.skillTwoName;
		curCharRandoData.skillArr[2] = curCharData.skillThreeName;
		charRandoDataMap[curCharName] = curCharRandoData;
	}

	for (auto& [curCharName, curCharData] : charRandoDataMap)
	{
		RValue curChar = g_ModuleInterface->CallBuiltin("ds_map_find_value", { characterData, curCharName.c_str() });
		setInstanceVariable(curChar, GML_attackID, curCharData.attackID);
		setInstanceVariable(curChar, GML_attackIcon, curCharData.attackIcon);
		setInstanceVariable(curChar, GML_attack, curCharData.attack);
		setInstanceVariable(curChar, GML_attackDesc, curCharData.attackDesc);
		setInstanceVariable(curChar, GML_specID, curCharData.specID);
		setInstanceVariable(curChar, GML_specIcon, curCharData.specIcon);
		setInstanceVariable(curChar, GML_specCD, curCharData.specCD);
		setInstanceVariable(curChar, GML_specName, curCharData.specName);
		setInstanceVariable(curChar, GML_specDesc, curCharData.specDesc);
		if (!curCharData.onCreate.IsUndefined())
		{
			setInstanceVariable(curChar, GML_onCreate, curCharData.onCreate);
		}
		if (!curCharData.sprites.IsUndefined())
		{
			setInstanceVariable(curCharData.sprites[0], GML_sprite1, getInstanceVariable(curChar, GML_sprite1));
			setInstanceVariable(curCharData.sprites[0], GML_sprite2, getInstanceVariable(curChar, GML_sprite2));
			setInstanceVariable(curChar, GML_sprites, curCharData.sprites);
		}
		RValue skillStruct;
		g_RunnerInterface.StructCreate(&skillStruct);
		for (int j = 0; j < 3; j++)
		{
			g_RunnerInterface.StructAddInt(&skillStruct, curCharData.skillArr[j].c_str(), 0);
		}
		setInstanceVariable(curChar, GML_perks, skillStruct);
	}
}

void parseJSONToVar(const nlohmann::json& inputJson, const char* varName, std::string& outputStr)
{
	try
	{
		inputJson.at(varName).get_to(outputStr);
	}
	catch (nlohmann::json::type_error& e)
	{
		DbgPrintEx(LOG_SEVERITY_ERROR, "Type Error: %s when parsing var %s to string", e.what(), varName);
		callbackManagerInterfacePtr->LogToFile(MODNAME, "Type Error: %s when parsing var %s to string", e.what(), varName);
	}
	catch (nlohmann::json::out_of_range& e)
	{
		DbgPrintEx(LOG_SEVERITY_ERROR, "Out of Range Error: %s when parsing var %s to string", e.what(), varName);
		callbackManagerInterfacePtr->LogToFile(MODNAME, "Out of Range Error: %s when parsing var %s to string", e.what(), varName);
	}
}

void from_json(const nlohmann::json& inputJson, charData& outputCharData)
{
	parseJSONToVar(inputJson, "mainWeaponCharName", outputCharData.mainWeaponCharName);
	parseJSONToVar(inputJson, "skillOneName", outputCharData.skillOneName);
	parseJSONToVar(inputJson, "skillTwoName", outputCharData.skillTwoName);
	parseJSONToVar(inputJson, "skillThreeName", outputCharData.skillThreeName);
	parseJSONToVar(inputJson, "specialCharName", outputCharData.specialCharName);
}

void to_json(nlohmann::json& outputJson, const charData& inputCharData)
{
	outputJson = nlohmann::json{
		{ "mainWeaponCharName", inputCharData.mainWeaponCharName },
		{ "skillOneName", inputCharData.skillOneName },
		{ "skillTwoName", inputCharData.skillTwoName },
		{ "skillThreeName", inputCharData.skillThreeName },
		{ "specialCharName", inputCharData.specialCharName },
	};
}