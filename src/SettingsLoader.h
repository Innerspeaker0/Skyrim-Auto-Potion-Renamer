#pragma once

namespace Settings {
	class SettingsLoader {
    private:
        static constexpr uint8_t MAX_POTIONS = 255;
        static constexpr uint8_t MAX_POTENCIES = 255;
        static constexpr uint8_t MAX_DESCRIPTORS = 64;
        static constexpr uint8_t MAX_EFFECTS = 4;

        void ReadPotionsIn(const Json::Value& potionsRoot, std::map<std::string, int>& descriptorNameMap,
                           int& descriptorIndex);

        void ReadPotenciesIn(const Json::Value& effectsRoot);

        void ReadDescriptorsIn(const Json::Value& descriptorsRoot, std::map<std::string, int>& descriptorNameMap,
                               int& descriptorIndex);

        Json::Value GetJson(const std::filesystem::path& jsonPath);

        // Source: https://github.com/Exit-9B/AlchemyPlus/blob/main/src/Settings/UserSettings.cpp
        RE::TESForm* GetFormFromIdentifier(const std::string& a_identifier);

    public: 
        enum DescriptorFormat {
            Before,
            After,
            Both
        };

        struct CustomPotion {
            int effectIDs[MAX_EFFECTS] = {};
            std::string name;
            DescriptorFormat format = Both;
            uint8_t effectCount = 0;
            int descriptorIndex = -1;

            CustomPotion() = default;

            CustomPotion(int effectIDs[MAX_EFFECTS], std::string_view p_name, DescriptorFormat p_format, uint8_t p_effectCount, int p_descriptorIndex = -1)
                : name(p_name), format(p_format), effectCount(p_effectCount), descriptorIndex(p_descriptorIndex) {
                for (uint8_t i = 0; i < effectCount; i++) {
                    this->effectIDs[i] = effectIDs[i];
                }
            };
        };

        struct Potency {
            float min;
            float max;
        };

        static SettingsLoader* GetSingleton();

        void LoadSettings();

        using PotionArray = RE::BSTArray<CustomPotion>;

        PotionArray potions = {};

        using PotencyMap = std::map<std::string, Potency>;

        PotencyMap potencies = {};

        using DescriptorMap = RE::BSTArray<RE::BSTArray<std::string>>;
        
        DescriptorMap descriptors = {};

        RE::BSTArray<std::string> defaultDescriptors = {};

        bool useRomanNumerals = false;

    private: 
        
        void ReadPotionFile(const std::filesystem::path& jsonPath, std::map<std::string, int>& descriptorNameMap,
                            int& descriptorIndex);

        void ReadSettingsFile(const std::filesystem::path& jsonPath, std::map<std::string, int>& descriptorNameMap,
                              int& descriptorIndex);
	};
}