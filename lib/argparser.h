#pragma once
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <iostream>

const char kGirlHelpArt[] = u8R"(
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⣿⣿⣿⣿⣷⢸⣿⣿⡜⢯⣷⡌⡻⣿⣿⣿⣆⢈⠻⠿⢿⣿⣿⣿⣿⣿⣿⣷⣦⣤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡁⢳⣿⣿⣿⣿⣿⣿⡜⣿⣿⣧⢀⢻⣷⠰⠈⢿⣿⣿⣧⢣⠉⠑⠪⢙⠿⠿⠿⠿⠿⠿⠿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣱⡇⡞⣿⣿⣿⣿⣿⣿⡇⣿⣿⡏⡄⣧⠹⡇⠧⠈⢻⣿⣿⡇⢧⢢⠀⠀⠑⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣇⢃⢿⣿⣿⣿⣿⣿⣷⣿⣿⠇⢃⣡⣤⡹⠐⣿⣀⢻⣿⣿⢸⡎⠳⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣾⣿⣿⠘⡸⣿⣿⣿⣿⣿⣿⣿⡿⣰⣿⣿⢟⡷⠈⠋⠃⠎⢿⣿⡏⣿⠀⠘⢆⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⡐⢹⣿⣿⡐⢡⢹⣿⣿⣿⣿⡏⣿⢣⣿⣿⡑⠁⠔⠀⠉⠉⠢⡘⣿⡇⣿⡇⠀⡀⠡⡀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠘⣿⣿⣇⠇⢣⢻⣿⣿⣿⡇⢇⣾⣿⣿⡆⢸⣤⡀⠚⢂⠀⢡⢿⡇⣿⡇⠀⢿⠀⠀⠄⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠠⠹⣿⣿⡘⣆⢣⠻⣿⣿⢈⣾⣿⣿⣿⣶⣸⣏⢀⣬⣋⡼⣠⢸⢹⣿⡇⢠⣼⠙⡄⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⡇⠁⠹⣿⣇⠹⡃⠃⠙⡇⠘⢿⣿⣿⣿⣿⣿⣏⣓⣉⣭⣴⣿⠘⢸⣿⠁⠘⠋⠀⠹⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢷⠀⠀⠈⢿⣇⠂⣷⠄⠐⠀⠘⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢠⢸⡏⠀⢀⣠⣴⣾⣿⣶⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠙⠆⠈⠢⠲⠥⣰⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⡞⣸⠁⠀⢸⣿⣿⣿⣿⣿⣿⡆⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢶⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠟⠄⠃⠀⠀⠘⣿⣿⣿⣿⣿⣿⣿⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⢿⣿⣿⣿⣿⡏⠹⣿⣿⡿⠫⠊⠀⠀⠀⣶⠀⢻⣿⣿⣿⣿⡿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠛⠻⠿⠿⠿⢋⠀⠀⠀⠀⢀⣼⣿⡆⠈⣿⣿⣿⡟⣱⡷⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢁⣁⡀⠨⣛⠿⠶⠄⢀⣠⣾⣿⣿⣷⠀⢹⣿⡟⣴⠈⢃⣶⠔⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⣿⣿⡄⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⡄⠈⣿⣿⡿⠀⡀⣿⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢙⠻⣿⣿⢀⠙⠻⠿⣿⣿⣿⣿⣿⣿⡇⠁⣿⠟⡀⠈⣧⢰⣿⠆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠿⠴⠮⣥⠻⢧⣤⣄⣀⡉⢩⣭⣍⣃⣀⣩⠎⢀⣼⠉⣼⡯⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠑⠁⣛⠓⢒⣒⣢⡭⢁⡈⠿⠿⠟⠹⠛⠁⠀⠀⠀⠰⠃⠂⠀⠀⠀)";
const char kHelpArt[] = R"( /$$                       /$$$$$$$$           /$$      /$$                     /$$                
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
const char kTrueStr[] = "true";
const char kFalseStr[] = "false";
const char kShortStr[] = "short";
const char kLongStr[] = "long";
const char kDescriptionStr[] = "description";
const char kDefaultStr[] = "default";

enum class ArgumentDataType {
    kInt,
    kFloat,
    kStr,
    kFlag,
    kNone
};

enum class ArgFlagMode {
    kArgument,
    kFlag,
    kFlagArgument
};

int IntMax(int a, int b) {
    return a > b ? a : b;
}

int MaxOfFour(int a, int b, int c, int d) {
    int ab = IntMax(a, b);
    int cd = IntMax(c, d);
    int output = IntMax(ab, cd);
    return output;
}

bool IsInt(const char* src) {
    if (src == nullptr || src[0] == '\0') {
        return false;
    }
    int index = 0;
    if (src[0] == '+' || src[0] == '-') {
        ++index;
    }
    if (src[index] == '\0') {
        return false;
    }
    while (src[index] != '\0') {
        if (!std::isdigit(src[index])) {
            return false;
        }
        ++index;
    }
    return true;
}

bool IsFloat(const char* src) {
    bool exponent = false;
    if (src == nullptr || src[0] == '\0') {
        return false;
    }
    int index = 0;
    if (src[0] == '+' || src[0] == '-') {
        ++index;
    }
    if (src[index] == '\0') {
        return false;
    }
    while (src[index] != '\0') {
        if (!std::isdigit(src[index]) && !(src[index] == '.' && src[index + 1] != '\0' && !exponent)) {
            return false;
        } else if (src[index] == '.' && src[index + 1] != '\0' && !exponent) {
            exponent = true;
        }
        ++index;
    }
    return true;
}


bool ParseInt(void* dest, const char* src) {
    if (!IsInt(src)) {
        return false;
    }
    *(int*) dest = std::atoi(src);
    return true;  
}
bool ParseStr(void* dest, const char* src) {
    if (!src) {
        return false;
    }
    std::strcpy((char*)dest, src);
    return true;
}
bool ParseFloat(void* dest, const char* src) {
    if (!IsFloat(src)) {
        return false;
    }
    *(float*) dest = std::atof(src);
    return true;
}

namespace nargparse {
    
    const int kNargsZeroOrMore = 0; // 0 - many
    const int kNargsOneOrMore = 1; // 1 - many
    const int kNargsOptional = 2; // 0 or 1
    const int kNargsRequired = 3; // 1
    const int kNargsZero = 4; // not used in tests, 0
    
    struct Argument {
        ArgumentDataType type;
        
        // flag
        bool* bound_flag = nullptr;
        char* short_flag = nullptr;
        char* long_flag = nullptr;
        // argument
        void* arguments = nullptr;
        int arguments_cap = 0;
        int arguments_size = 0;
        
        void* first_value = nullptr;
        int nargs;
        char* name = nullptr;
        char* help_message = nullptr;
        void* validator = nullptr;
        bool (*parser_func)(void* dest, const char* arg);
    };
    void ResizeArguments(Argument*& arguments, int& capacity) {
        int temp_capacity = capacity;
        if (capacity == 0) {
            temp_capacity = 2;
        } else {
            temp_capacity = capacity * 2;
        }
        Argument* new_args = new Argument[temp_capacity];
        for (int i = 0; i < capacity; ++i) {
            new_args[i] = arguments[i];
        }
        delete[] arguments;
        arguments = new_args;
        capacity = temp_capacity;
    }
    struct ArgumentParser {
        char* parser_name;
        Argument* arguments = nullptr;
        int arguments_capacity = 0;
        int arguments_size = 0;
    };

    ArgumentParser CreateParser(const char* name) {
        ArgumentParser parser;
        parser.parser_name = new char[strlen(name) + 1];
        std::strcpy(parser.parser_name, name);
        parser.arguments = nullptr;
        parser.arguments_capacity = 0;
        ResizeArguments(parser.arguments, parser.arguments_capacity);
        return parser;
    }

    int GetMaxArgLen(const ArgumentParser& parser) {
        int max_arg_len = MaxOfFour(
            std::strlen(kShortStr),
            std::strlen(kLongStr),
            std::strlen(kDescriptionStr),
            std::strlen(kFalseStr)
        );
        
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            int short_len = parser.arguments[arg_index].short_flag ? std::strlen(parser.arguments[arg_index].short_flag) : 0;
            int long_len  = parser.arguments[arg_index].long_flag  ? std::strlen(parser.arguments[arg_index].long_flag)  : 0;
            int name_len  = parser.arguments[arg_index].name       ? std::strlen(parser.arguments[arg_index].name)       : 0;
            max_arg_len = MaxOfFour(max_arg_len, short_len, long_len, name_len);
        }
        return max_arg_len + 3;
    }
    void CopyChars(char*& dest, const char* src) {
        if (!src) {
            dest = nullptr;
            return;
        }
        dest = new char[std::strlen(src) + 1];
        std::strcpy(dest, src);
    }
    void AddArgumentInternal(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        void* first_value,
        bool* bound_flag,
        const char* name,
        int nargs,
        void* validator, 
        const char* help_message,
        ArgumentDataType type,
        bool (*parser_func)(void* dest, const char* arg)) {

        Argument new_arg;
        std::memset(&new_arg, 0, sizeof(new_arg));

        CopyChars(new_arg.short_flag, short_flag);
        CopyChars(new_arg.long_flag, long_flag);
        CopyChars(new_arg.name, name);
        CopyChars(new_arg.help_message, help_message);
        
        new_arg.bound_flag = bound_flag;
        new_arg.first_value = first_value;
        new_arg.type = type;
        new_arg.nargs = nargs;
        new_arg.validator = validator;
        new_arg.parser_func = parser_func;

        int size = parser.arguments_size;
        if (size >= parser.arguments_capacity) {
            ResizeArguments(parser.arguments, parser.arguments_capacity);
        }
        parser.arguments[size] = new_arg;
        parser.arguments_size = size + 1;
    }

    // Flags
    void AddFlag(ArgumentParser& parser, 
        const char* short_flag, 
        const char* long_flag, 
        bool* bound_flag, 
        const char* name, 
        bool default_value = false) {

        *bound_flag = default_value;
        AddArgumentInternal(parser, 
            short_flag, 
            long_flag, 
            nullptr,
            bound_flag, 
            name, 
            kNargsZero, 
            nullptr, 
            nullptr, 
            ArgumentDataType::kFlag,
            nullptr);
    }

    // Arguments without flags
    void AddArgument(ArgumentParser& parser, 
        int* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const int&) = nullptr, 
        const char* help_message = nullptr) {
        
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            dest, nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            ArgumentDataType::kInt, 
            ParseInt);
    }

    void AddArgument(ArgumentParser& parser, 
        float* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const float&) = nullptr, 
        const char* help_message = nullptr) {
        
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            dest, nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            ArgumentDataType::kFloat, 
            ParseFloat);
    }

    void AddArgument(ArgumentParser& parser, 
        char* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr) {
        
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            dest, nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            ArgumentDataType::kStr, 
            ParseStr);
    }

    // Arguments with flags
    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        int* dest,
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const int&) = nullptr, 
        const char* help_message = nullptr) {

        AddArgumentInternal(parser, 
            short_flag, long_flag, 
            dest, nullptr, 
            name, nargs, 
            (void*)validator, 
            help_message, 
            ArgumentDataType::kInt, 
            ParseInt);
    }

    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        float* dest,
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const float&) = nullptr, 
        const char* help_message = nullptr) {

        AddArgumentInternal(parser, 
            short_flag, long_flag, 
            dest, 
            nullptr, 
            name, nargs, 
            (void*)validator, 
            help_message, 
            ArgumentDataType::kFloat, 
            ParseFloat);
    }

    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        char* dest,   
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr) {

        AddArgumentInternal(parser, 
            short_flag, long_flag, 
            dest, 
            nullptr, 
            name, nargs, 
            (void*)validator, 
            help_message, 
            ArgumentDataType::kStr, 
            ParseStr);
    }

    void AddHelp(ArgumentParser& parser) {
        bool temp = false;
        AddFlag(parser, "-h", "--help", &temp, "Help");
    };
    void PrintHelpWord(const char* word, int max_arg_len, bool endline = false) {
        int word_len = word ? std::strlen(word) : 0;
        if (word_len == 0) {
            std::cout << "no";
            word_len = 2;
        } else {
            std::cout << word;
        }
        for (int i = word_len; i < max_arg_len; ++i) {
            std::cout<<' ';
        }
        std::cout << '|';
        if (endline) {
            std::cout << std::endl;
        }
    }
    void PrintLine(int max_arg_len, const char vertical, const char horizontal) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < max_arg_len ; ++j) {
                std::cout << vertical;
            }
            std::cout << horizontal;
        }
        std::cout << std::endl;
    }
    void PrintHelpHeader(int max_arg_len) {
        PrintHelpWord(kShortStr, max_arg_len);
        PrintHelpWord(kLongStr, max_arg_len);
        PrintHelpWord(kDescriptionStr, max_arg_len);
        PrintHelpWord(kDefaultStr, max_arg_len,true);
        PrintLine(max_arg_len, '-', '|');
    }
    void PrintHelp(ArgumentParser& parser) {
        std::cout << "parser name: " << parser.parser_name << std::endl; 
        int max_arg_len = GetMaxArgLen(parser);
        PrintHelpHeader(max_arg_len);
        int max_arg_index = parser.arguments_size;
        bool temp_bound_flag = false;
        for (int arg_index = 0; arg_index < max_arg_index; ++arg_index) {
            temp_bound_flag = parser.arguments[arg_index].bound_flag;
            PrintHelpWord(parser.arguments[arg_index].short_flag, max_arg_len);
            PrintHelpWord(parser.arguments[arg_index].long_flag, max_arg_len);
            PrintHelpWord(parser.arguments[arg_index].name, max_arg_len);
            if (temp_bound_flag) {
                PrintHelpWord(kTrueStr, max_arg_len,true);
            } else {
                PrintHelpWord(kFalseStr, max_arg_len,true);
            }
        }
        //std::cout << "made by ZaWarka" << std::endl;
        PrintLine(max_arg_len, '-', '-');
        std::cout << kHelpArt << std::endl;
    }
    int GetRepeatedCount(ArgumentParser& parser, const char* name) {
        if (name == nullptr) {
            return 0;
        }
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            if (parser.arguments[arg_index].name == nullptr) {
                continue;
            }
            int cmp = std::strcmp(parser.arguments[arg_index].name, name);
            if (cmp == 0) {
                return parser.arguments[arg_index].arguments_size;
            }
        }
        return 0;
    }
    void GetRepeated(ArgumentParser& parser, const char* name, int index, void*);

    void FreeParser(ArgumentParser& parser) {
        delete[] parser.parser_name;
        for (int i = 0; i < parser.arguments_size; ++i) {
            delete[] parser.arguments[i].short_flag;
            delete[] parser.arguments[i].long_flag;
            delete[] parser.arguments[i].name;
            delete[] parser.arguments[i].help_message;
        }
        delete[] parser.arguments;
        parser.arguments = nullptr;
    }

    bool Parse();
}