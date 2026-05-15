#pragma once
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <iostream>

const char kHelpArt[] = R"(
 /$$                       /$$$$$$$$           /$$      /$$                     /$$                
| $$                      |_____ $$           | $$  /$ | $$                    | $$                
| $$$$$$$  /$$   /$$           /$$/   /$$$$$$ | $$ /$$$| $$  /$$$$$$   /$$$$$$ | $$   /$$  /$$$$$$ 
| $$__  $$| $$  | $$          /$$/   |____  $$| $$/$$ $$ $$ |____  $$ /$$__  $$| $$  /$$/ |____  $$
| $$  \ $$| $$  | $$         /$$/     /$$$$$$$| $$$$_  $$$$  /$$$$$$$| $$  \__/| $$$$$$/   /$$$$$$$
| $$  | $$| $$  | $$        /$$/     /$$__  $$| $$$/ \  $$$ /$$__  $$| $$      | $$_  $$  /$$__  $$
| $$$$$$$/|  $$$$$$$       /$$$$$$$$|  $$$$$$$| $$/   \  $$|  $$$$$$$| $$      | $$ \  $$|  $$$$$$$
|_______/  \____  $$      |________/ \_______/|__/     \__/ \_______/|__/      |__/  \__/ \_______/
           /$$  | $$                                                                               
          |  $$$$$$/                                                                               
           \______/                                                                                )";

enum ArgumentDataType {
    kInt,
    kFloat,
    kStr,
    kFlag
};

namespace nargparse {
    
    const int kNargsZeroOrMore = 0; 
    const int kNargsOneOrMore = 1;
    const int kNargsOptional = 2; 
    const int kNargsRequired = 3;
    const int kNargsZero = 4;
    
    struct Argument {
        
        char* short_flag = nullptr;
        char* long_flag = nullptr;
        char* name = nullptr;
        char* help_message = nullptr;
        
        void* first_value = nullptr;
        ArgumentDataType type;
        int nargs;
        
        bool flag_was_set = false;
        bool* bound_flag = nullptr;
        bool default_value = false;
        
        bool (*parser_func)(void* dest, const char* arg) = nullptr;
        
        void* validator = nullptr;
        
        void* arguments = nullptr;
        int element_size = 0;
        int arguments_cap = 0;
        int arguments_size = 0;
        bool was_fisrt_set = false;
    };
    struct ArgumentParser {
        char* parser_name;
        Argument* arguments = nullptr;
        int arguments_capacity = 0;
        int arguments_size = 0;
        bool help_requested = false;
        size_t max_arg_len = 256;
    };
    
    ArgumentParser CreateParser(const char* name, size_t max_arg_len = 256);

    void AddFlag(ArgumentParser& parser, 
        const char* short_flag, 
        const char* long_flag, 
        bool* bound_flag, 
        const char* name, 
        bool default_value = false);

    void AddArgument(ArgumentParser& parser, 
        int* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const int&) = nullptr, 
        const char* help_message = nullptr);

    void AddArgument(ArgumentParser& parser, 
        float* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const float&) = nullptr, 
        const char* help_message = nullptr);

    void AddArgument(ArgumentParser& parser, 
        char* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr);

    void AddArgument(ArgumentParser& parser, 
        void* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr);
        // Arguments with flags
    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        int* dest,
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const int&) = nullptr, 
        const char* help_message = nullptr);

    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        float* dest,
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const float&) = nullptr, 
        const char* help_message = nullptr);

    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        char* dest,   
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr);

    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        void* dest,   
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr);

    void AddHelp(ArgumentParser& parser);

    void PrintHelp(ArgumentParser& parser);

    int GetRepeatedCount(ArgumentParser& parser, const char* name);
    
    bool GetRepeated(ArgumentParser& parser, const char* name, int index, void* value = nullptr);
    
    void FreeParser(nargparse::ArgumentParser& parser);

    bool Parse(ArgumentParser& parser, int argc, const char* const* argv);
} // namespace nargparse