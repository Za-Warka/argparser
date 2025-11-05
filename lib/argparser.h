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

const char kTrueStr[] = "true";
const char kFalseStr[] = "false";
const char kShortStr[] = "short";
const char kLongStr[] = "long";
const char kDescriptionStr[] = "description";
const char kDefaultStr[] = "default";
const char kShortFlagBegin[] = "-";
const char kLongFlagBegin[] = "--";
const char kEquals[] = "=";

enum class ArgumentDataType {
    kInt,
    kFloat,
    kStr,
    kFlag
};

enum class ArgFlagMode {
    kArgument,
    kFlag,
    kFlagArgument
};

enum class TokenType {
    kShortFlag,
    kLongFlag,
    kShortArg,
    kLongArg,
    KPosArg,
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
    int temp = std::atoi(src);
    std::memcpy(dest, &temp, sizeof(int));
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
    float temp = std::atof(src);
    std::memcpy(dest, &temp, sizeof(float));
    return true;
}

namespace nargparse {
    
    const int kNargsZeroOrMore = 0; // 0 - many 
    const int kNargsOneOrMore = 1; // 1 - many
    const int kNargsOptional = 2; // 0 or 1
    const int kNargsRequired = 3; // 1
    const int kNargsZero = 4; // not used in tests, 0
    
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
        
        bool (*parser_func)(void* dest, const char* arg);
        
        void* validator = nullptr;
        
        void* arguments = nullptr;
        int element_size = 0;
        int arguments_cap = 0;
        int arguments_size = 0;
        bool was_fisrt_set = false;
    };
    void ResizeArgList(Argument*& arguments, int& capacity, int old_size) {
        int temp_capacity = capacity == 0 ? 2 : capacity * 2;
        Argument* new_args = new Argument[temp_capacity];
        for (int i = 0; i < old_size; ++i) {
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
        bool help_requested = false;
        size_t max_arg_len = 256;
    };
    
    ArgumentParser CreateParser(const char* name, size_t max_arg_len = 256) {
        ArgumentParser parser;
        parser.parser_name = new char[strlen(name) + 1];
        std::strcpy(parser.parser_name, name);
        parser.arguments = nullptr;
        parser.arguments_capacity = 0;
        parser.arguments_size = 0;
        parser.max_arg_len = max_arg_len;
        ResizeArgList(parser.arguments, parser.arguments_capacity, 0);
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
            
            switch (type) {
            case ArgumentDataType::kInt:
            new_arg.element_size = sizeof(int);
                break;
                case ArgumentDataType::kFloat:
                new_arg.element_size = sizeof(float);
                break;
                case ArgumentDataType::kStr:
                new_arg.element_size = sizeof(char*);
                break;
                case ArgumentDataType::kFlag:
                new_arg.element_size = 0;
                break;
                default:
                new_arg.element_size = 0;
            }

            int size = parser.arguments_size;
            if (size >= parser.arguments_capacity) {
                ResizeArgList(parser.arguments, parser.arguments_capacity, parser.arguments_size);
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
    void AddArgument(ArgumentParser& parser, 
        void* dest,
        const char* name, 
        int nargs = kNargsOptional, 
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr) {
    
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            static_cast<char*>(dest), nullptr, 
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
    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        void* dest,   
        const char* name,
        int nargs = kNargsOptional,
        bool (*validator)(const char* const&) = nullptr, 
        const char* help_message = nullptr) {

            AddArgumentInternal(parser, 
                short_flag, long_flag, 
                static_cast<char*>(dest), 
                nullptr, 
                name, nargs, 
            (void*)validator, 
            help_message, 
            ArgumentDataType::kStr, 
            ParseStr);
        }

        void AddHelp(ArgumentParser& parser) {
            AddFlag(parser, "-h", "--help", &parser.help_requested, "Help");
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
        if (parser.parser_name == nullptr) {
            std::cout << "Parser has been freed. No help available." << std::endl;
            std::cout << "Try to print help before making parser free." << std::endl;
            std::cout << kHelpArt << std::endl;
            return;
        }
        std::cout << "Parser name: " << parser.parser_name << std::endl;
        if (parser.arguments_size == 0 || parser.arguments == nullptr) {
            std::cout << "No arguments configured." << std::endl;
            std::cout << kHelpArt << std::endl;
            return;
        }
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
    
    bool GetRepeated(ArgumentParser& parser, const char* name, int index, void* value = nullptr) {
        if (name == nullptr || value == nullptr) {
            return false;
        }
        Argument* target = nullptr;
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            if (std::strcmp(name, parser.arguments[arg_index].name) == 0) {
                target = &parser.arguments[arg_index];
                break;
            }
        }
        if (target == nullptr || index < 0 || index >= target->arguments_size) {
            return false;
        }
        unsigned char* base = static_cast<unsigned char*>(target->arguments);
        unsigned char* source = base + index * target->element_size;
        std::memcpy(value, source, target->element_size);
        return true;
    }
    
    void FreeParser(nargparse::ArgumentParser& parser) {
        if (!parser.parser_name) return;
        delete[] parser.parser_name;
        parser.parser_name = nullptr;

        for (int i = 0; i < parser.arguments_size; ++i) {
            auto& a = parser.arguments[i];
            delete[] a.short_flag;
            delete[] a.long_flag;
            delete[] a.name;
            delete[] a.help_message;

            if (a.arguments) {
                if (a.type == ArgumentDataType::kStr) {
                    char** arr = static_cast<char**>(a.arguments);
                    for (int j = 0; j < a.arguments_size; ++j) {
                        delete[] arr[j];
                    }
                }
                delete[] static_cast<unsigned char*>(a.arguments);
                a.arguments = nullptr;
                a.arguments_cap = a.arguments_size = 0;
            }
        }
        delete[] parser.arguments;
        parser.arguments = nullptr;
        parser.arguments_capacity = parser.arguments_size = 0;
    }

    bool IsFlag(const ArgumentParser& parser, const char* token) {
        if (!token || !parser.arguments) {
            return false;
        }
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (arg.type != ArgumentDataType::kFlag) {
                continue;
            }
            bool long_cmp = arg.long_flag ? std::strcmp(token, arg.long_flag) == 0 : false;
            bool short_cmp = arg.short_flag ? std::strcmp(token, arg.short_flag) == 0 : false; 
            if (short_cmp || long_cmp) {
                return true;
            }
        }
        return false;
        
    }

    bool IsPositional(const Argument& arg) {
        bool type_cmp = arg.type != ArgumentDataType::kFlag;
        bool short_cmp = !arg.short_flag;
        bool long_cmp = !arg.long_flag;
        return type_cmp && short_cmp && long_cmp;
    }

    void SetFlag(ArgumentParser& parser, const char* token) {
        if (!token || !parser.arguments) {
            return;
        }
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            Argument& arg = parser.arguments[arg_index];
            if (arg.type != ArgumentDataType::kFlag) {
                continue;
            }
            bool long_cmp = arg.long_flag ? std::strcmp(token, arg.long_flag) == 0 : false;
            bool short_cmp = arg.short_flag ? std::strcmp(token, arg.short_flag) == 0 : false; 
            if (short_cmp || long_cmp) {
                arg.flag_was_set = true;
                *arg.bound_flag = true;
            }
        }
    }
    bool MatchLong(const ArgumentParser& parser, const char* token, 
        int& long_arg_index, const char*& inline_value) {
        
        if (!token || std::strncmp(token, "--", 2) != 0) {
            return false;
        }
        const char* eq = std::strchr(token, '=');
        const char* end = eq ? eq : (token + std::strlen(token));
        const size_t name_len = static_cast<size_t>(end - token);

        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (arg.type == ArgumentDataType::kFlag || !arg.long_flag) {
                continue;
            }
            bool len_cmp = name_len == std::strlen(arg.long_flag);
            if (!len_cmp) {
                continue;
            }
            bool input_cmp = std::strncmp(token, arg.long_flag, name_len) == 0;
            if (!input_cmp) {
                continue;
            }
            long_arg_index = arg_index;
            inline_value = eq ? eq + 1 : nullptr;
            return true;
        }
        return false;
    }
    bool MatchShort(const ArgumentParser& parser, const char* token, 
        int& short_arg_index) {
        
        if (!token || token[0] != '-' || token[1] == '-') {
            return false;
        }
        if (std::strlen(token) == 1) {
            return false;
        }
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (arg.type == ArgumentDataType::kFlag || !arg.short_flag) {
                continue;
            }
            if (std::strcmp(token, arg.short_flag) == 0) {
                short_arg_index = arg_index;
                return true;
            }
        }
        return false;
    }
    bool MatchPositional(const ArgumentParser& parser, int& pos_arg_count, int& pos_index) {
        if (!parser.arguments) {
            return false;
        }
        int seen_args = 0;
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            if (IsPositional(parser.arguments[arg_index])) {
                if (seen_args == pos_arg_count) {
                    pos_index = arg_index;
                    return true;
                }
                ++seen_args;
            }
        }
        return false;
    }
    bool AllowsRepeat(const Argument& arg) {
        return arg.nargs == kNargsOneOrMore || arg.nargs == kNargsZeroOrMore;
    }
    void ResizeArgs(Argument& arg) {
        int new_cap = arg.arguments_cap == 0 ? 4 : arg.arguments_cap * 2;
        unsigned char* new_mem = new unsigned char[new_cap * arg.element_size];
        if (arg.arguments_cap != 0) {
            std::memcpy(new_mem, arg.arguments, arg.arguments_size * arg.element_size);
            delete[] static_cast<unsigned char*>(arg.arguments);
        }
        arg.arguments = new_mem;
        arg.arguments_cap = new_cap;
    }
    void AddValue(Argument& arg, int v) {
        if (arg.arguments_size == arg.arguments_cap) {
            ResizeArgs(arg);
        }
        unsigned char* base = static_cast<unsigned char*>(arg.arguments);
        std::memcpy(base + arg.arguments_size * arg.element_size, &v, sizeof(int));
        ++arg.arguments_size;
    }
    
    void AddValue(Argument& arg, float v) {
        if (arg.arguments_size == arg.arguments_cap) {
            ResizeArgs(arg);
        }
        unsigned char* base = static_cast<unsigned char*>(arg.arguments);
        std::memcpy(base + arg.arguments_size * arg.element_size, &v, sizeof(float));
        ++arg.arguments_size;
    }
    void AddValue(Argument& arg, const char* v) {
        if (arg.arguments_size == arg.arguments_cap) {
            ResizeArgs(arg);
        }
        char** base = static_cast<char**>(arg.arguments);
        char* copy = new char[std::strlen(v) + 1];
        std::strcpy(copy, v);
        base[arg.arguments_size] = copy;
        ++arg.arguments_size;
    }
    
    void SaveFirstValue(Argument& arg, int& v) {
        if (!arg.was_fisrt_set && arg.first_value) {
            std::memcpy(arg.first_value, &v, sizeof(int));
            arg.was_fisrt_set = true;
        }
    }
    void SaveFirstValue(Argument& arg, float& v) {
        if (!arg.was_fisrt_set && arg.first_value) {
            std::memcpy(arg.first_value, &v, sizeof(float));
            arg.was_fisrt_set = true;
        }
    }
    bool SaveFirstValue(ArgumentParser& parser, Argument& arg, const char* v) {
        if (!arg.was_fisrt_set && arg.first_value) {
            if (std::strlen(v) >= parser.max_arg_len) {
                return false;
            }
            std::strcpy(static_cast<char*>(arg.first_value), v);
            arg.was_fisrt_set = true;
        }
        return true;
    }
    bool SaveValue(Argument& arg, int v) {
        if (arg.arguments_size > 0 && !AllowsRepeat(arg)) {
            return false;
        }
        SaveFirstValue(arg, v);
        AddValue(arg, v);
        return true;
    }
    bool SaveValue(Argument& arg, float v) {
        if (arg.arguments_size > 0 && !AllowsRepeat(arg)) {
            return false;
        }
        SaveFirstValue(arg, v);
        AddValue(arg, v);
        return true;
    }
    bool SaveValue(ArgumentParser& parser, Argument& arg, const char* v) {
        if (arg.arguments_size > 0 && !AllowsRepeat(arg)) {
            return false;
        }
        if (!SaveFirstValue(parser, arg, v)) {
            return false;
        }
        if (std::strlen(v) >= parser.max_arg_len) {
            return false;
        }
        AddValue(arg, v);
        return true;
    }
    bool ParseValidateSet(ArgumentParser& parser, Argument& arg, const char* value) {
        if (!value) {
            value = "";
        }
        switch (arg.type) {
            case ArgumentDataType:: kInt: {
                int v = 239;
                if (!arg.parser_func || !arg.parser_func(&v, value)) {
                    return false;
                }
                auto validate = reinterpret_cast<bool (*)(const int&)>(arg.validator);
                if (validate && !validate(v)) {
                    return false;
                }
                return SaveValue(arg, v);
            }
            case ArgumentDataType::kFloat: {
                float v = 0.239f;
                if (!arg.parser_func || !arg.parser_func(&v, value)) {
                    return false;
                }
                auto validate = reinterpret_cast<bool (*)(const float&)>(arg.validator);
                if (validate && !validate(v)) {
                    return false;
                }
                return SaveValue(arg, v);
            }
            case ArgumentDataType::kStr: {
                if (std::strlen(value) >= parser.max_arg_len) {
                    return false;
                }
                auto validate = reinterpret_cast<bool (*)(const char* const&)>(arg.validator);
                if (validate && !validate(value)) {
                    return false;
                }
                return SaveValue(parser, arg, value);
            }
            default: 
                return false;
        }
    }

    bool FinalCheck(const ArgumentParser& parser) {
        if (!parser.arguments) {
            return false;
        }
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (arg.type == ArgumentDataType::kFlag) {
                continue;
            }
            switch (arg.nargs) {
                case kNargsOptional: {
                    if (arg.arguments_size > 1) {
                        return false;
                    }
                    break;
                }
                case kNargsRequired: {
                    if (arg.arguments_size != 1) {
                        return false;
                    }
                    break;
                }
                case kNargsOneOrMore: {
                    if (arg.arguments_size < 1) {
                        return false;
                    }
                    break;
                }
                case kNargsZeroOrMore: 
                case kNargsZero:
                default:
                    break;
            }
        }
        return true;
    }
    bool Parse(ArgumentParser& parser, int argc, const char* const* argv) {
        int pos_arg_count = 0;
        for (int cli_arg_index = 1; cli_arg_index < argc; ++cli_arg_index) {
            const char* token = argv[cli_arg_index];
            
            // nullptr
            if (!token) {
                continue;
            }

            // flags
            if (IsFlag(parser, token)) {
                SetFlag(parser, token);
                continue;
            }

            // long options
            int long_arg_index = -1;
            const char* inline_value = nullptr;
            if (MatchLong(parser, token, long_arg_index, inline_value)) {
                Argument& arg = parser.arguments[long_arg_index];
                const char* value = nullptr;
                if (inline_value) {
                    value = inline_value;
                } else {
                    if (cli_arg_index + 1 >= argc) {
                        return false;
                    }
                    ++cli_arg_index;
                    value = argv[cli_arg_index];
                }
                if (!ParseValidateSet(parser, arg, value)) {
                    return false;
                }
                continue;
            }

            // short options
            int short_arg_index = -1;
            if (MatchShort(parser, token, short_arg_index)) {
                Argument& arg = parser.arguments[short_arg_index];
                if (cli_arg_index + 1 >= argc) {
                    return false;
                }
                ++cli_arg_index;
                const char* value = argv[cli_arg_index];
                if (!ParseValidateSet(parser, arg, value)) {
                    return false;
                }
                continue;
            }

            // positionals
            int pos_index = -1;
            if (!MatchPositional(parser, pos_arg_count, pos_index)) {
                return false;
            }
            Argument& arg = parser.arguments[pos_index];

            if (!ParseValidateSet(parser, arg, token)) {
                return false;
            }
            if (arg.nargs == kNargsRequired || arg.nargs == kNargsOptional) {
                ++pos_arg_count;
            }
        }
        return FinalCheck(parser);
    }
}