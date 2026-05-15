#include "argparser.h"
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <iostream>

int IntMax(int a, int b) {
    return a > b ? a : b;
}

int MaxOfFour(int a, int b, int c, int d) {
    int ab = IntMax(a, b);
    int cd = IntMax(c, d);
    int output = IntMax(ab, cd);
    return output;
}

bool CheckIntDigit(const char* src, int& index) {
    if (!std::isdigit(src[index])) {
        return false;
    }
    ++index;
    return true;
}

bool CheckFloatDigit(const char* src, int& index, bool& exponent) {
    if (!std::isdigit(src[index]) && !(src[index] == '.' && src[index + 1] != '\0' && !exponent)) {
        return false;
    } else if (src[index] == '.' && src[index + 1] != '\0' && !exponent) {
        exponent = true;
    }
    ++index;
    return true;
}

void CountSign(const char* src, int& index) {
    if (src[0] == '+' || src[0] == '-') {
        ++index;
    }
}

bool IsInt(const char* src) {
    if (!src || src[0] == '\0') {
        return false;
    }
    int index = 0;
    CountSign(src, index);
    while (src[index] != '\0') {
        if (!CheckIntDigit(src, index)) {
            return false;
        }
    }
    return true;
}

bool IsFloat(const char* src) {
    if (!src || src[0] == '\0') {
        return false;
    }
    bool exponent = false;
    int index = 0;
    CountSign(src, index);
    while (src[index] != '\0') {
        if (!CheckFloatDigit(src, index, exponent)) {
            return false;
        }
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
    void ResizeArgList(Argument*& arguments, int& capacity, int size) {
        int temp_capacity = capacity == 0 ? 4 : capacity * 2;
        Argument* new_args = new Argument[temp_capacity];
        for (int i = 0; i < size; ++i) {
            new_args[i] = arguments[i];
        }
        delete[] arguments;
        arguments = new_args;
        capacity = temp_capacity;
    }

    void UpdateArgList(Argument*& arguments, int& capacity, int size) {
        if (capacity == size) {
            ResizeArgList(arguments, capacity, size);
        }
    }

    ArgumentParser CreateParser(const char* name, size_t max_arg_len) {
        ArgumentParser parser;
        parser.parser_name = new char[strlen(name) + 1];
        std::strcpy(parser.parser_name, name);
        parser.max_arg_len = max_arg_len;
        ResizeArgList(parser.arguments, parser.arguments_capacity, 0);
        return parser;
    }
    
    void CopyChars(char*& dest, const char* src) {
        if (!src) {
            dest = nullptr;
            return;
        }
        dest = new char[std::strlen(src) + 1];
        std::strcpy(dest, src);
    }

    void SetArgumentChars(Argument& new_arg, const char* short_flag,
        const char* long_flag, const char* name, const char* help_message) {
        
        CopyChars(new_arg.short_flag, short_flag);
        CopyChars(new_arg.long_flag, long_flag);
        CopyChars(new_arg.name, name);
        CopyChars(new_arg.help_message, help_message);
    }

    int TypeSize(ArgumentDataType type) {
        return (type == kInt) ? sizeof(int) :
            (type == kFloat) ? sizeof(float) :
            (type == kStr) ? sizeof(char*) : 0;
    }

    void SetArgumentType(Argument& new_arg, ArgumentDataType type) {
        new_arg.type = type;
        new_arg.element_size = TypeSize(type);
    }

    void SetArgToParser(ArgumentParser& parser, Argument& new_arg) {
        UpdateArgList(parser.arguments, parser.arguments_capacity, parser.arguments_size);
        parser.arguments[parser.arguments_size] = new_arg;
        parser.arguments_size = parser.arguments_size + 1;
    }

    void SetArgumentStuff(Argument& new_arg, bool* bound_flag, void* first_value, 
        int nargs, void* validator, bool (*parser_func)(void* dest, const char* arg)) {
        
        new_arg.bound_flag = bound_flag;
        new_arg.first_value = first_value;
        new_arg.nargs = nargs;
        new_arg.validator = validator;
        new_arg.parser_func = parser_func;
    }

    void AddArgumentInternal(ArgumentParser& parser, const char* short_flag, const char* long_flag, 
        void* first_value, bool* bound_flag, const char* name, int nargs, void* validator, const char* help_message, ArgumentDataType type, bool (*parser_func)(void*, const char*)) {
            Argument new_arg;
            SetArgumentChars(new_arg, short_flag, long_flag, name, help_message);
            SetArgumentStuff(new_arg, bound_flag, first_value, nargs, validator, parser_func);
            SetArgumentType(new_arg, type);
            SetArgToParser(parser, new_arg);
        }

     void AddFlag(ArgumentParser& parser, 
        const char* short_flag, 
        const char* long_flag, 
        bool* bound_flag, 
        const char* name, 
        bool default_value) {

            *bound_flag = default_value;
            AddArgumentInternal(parser, short_flag, long_flag, 
                nullptr, 
                bound_flag, name, 
                kNargsZero, 
                nullptr, 
                nullptr, 
                kFlag, 
                nullptr);
        }

    void AddArgument(ArgumentParser& parser, 
        int* dest,
        const char* name, 
        int nargs, 
        bool (*validator)(const int&), 
        const char* help_message) {

        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            dest, nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            kInt, 
            ParseInt);
        }

    void AddArgument(ArgumentParser& parser, 
        float* dest,
        const char* name, 
        int nargs, 
        bool (*validator)(const float&), 
        const char* help_message) {
        
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            dest, nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            kFloat, 
            ParseFloat);
    }

    void AddArgument(ArgumentParser& parser, 
        char* dest,
        const char* name, 
        int nargs, 
        bool (*validator)(const char* const&), 
        const char* help_message) {
            
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            dest, nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            kStr, 
            ParseStr);
    }

    void AddArgument(ArgumentParser& parser, 
        void* dest,
        const char* name, 
        int nargs, 
        bool (*validator)(const char* const&), 
        const char* help_message) {
    
        AddArgumentInternal(parser, 
            nullptr, nullptr, 
            static_cast<char*>(dest), nullptr, 
            name, nargs, 
            (void*) validator, 
            help_message, 
            kStr, 
            ParseStr);
        }
        
    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        int* dest,
        const char* name,
        int nargs,
        bool (*validator)(const int&), 
        const char* help_message) {
            
            AddArgumentInternal(parser, 
            short_flag, long_flag, 
            dest, nullptr, 
            name, nargs, 
            (void*)validator, 
            help_message, 
            kInt, 
            ParseInt);
    }
    
    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        float* dest,
        const char* name,
        int nargs,
        bool (*validator)(const float&), 
        const char* help_message) {
            
        AddArgumentInternal(parser, 
            short_flag, long_flag, 
            dest, 
            nullptr, 
            name, nargs, 
            (void*)validator, 
            help_message, 
            kFloat, 
            ParseFloat);
        }
            
        void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        char* dest,   
        const char* name,
        int nargs,
        bool (*validator)(const char* const&), 
        const char* help_message) {
            
            AddArgumentInternal(parser, 
            short_flag, long_flag, 
            dest, 
            nullptr, 
            name, nargs, 
            (void*)validator, 
            help_message, 
            kStr, 
            ParseStr);
    }

    void AddArgument(ArgumentParser& parser, 
        const char* short_flag,
        const char* long_flag,
        void* dest,   
        const char* name,
        int nargs,
        bool (*validator)(const char* const&), 
        const char* help_message) {
            
            AddArgumentInternal(parser, 
                short_flag, long_flag, 
                static_cast<char*>(dest), 
                nullptr, 
                name, nargs, 
                (void*)validator, 
                help_message, 
                kStr, 
                ParseStr);
            }
            
            void AddHelp(ArgumentParser& parser) {
                AddFlag(parser, "-h", "--help", &parser.help_requested, "Help");
            }
            
    int Maximize(const ArgumentParser& parser, Argument& arg) {
        return MaxOfFour(
            std::strlen("short"),
            std::strlen("long"),
            std::strlen("description"),
            std::strlen("false"));
    }
    
    int GetMaxArgLen(const ArgumentParser& parser) {
        int max_arg_len = 0;
        int short_len = 0;
        int long_len = 0;
        int name_len = 0;
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            Argument& arg = parser.arguments[arg_index];
            max_arg_len = std::max(max_arg_len, Maximize(parser, arg));
        }
        
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            if (parser.arguments[arg_index].short_flag) {
                short_len = std::strlen(parser.arguments[arg_index].short_flag);
            }
            if (parser.arguments[arg_index].long_flag) {
                long_len = std::strlen(parser.arguments[arg_index].long_flag);
            }
            if (parser.arguments[arg_index].name) {
                name_len = std::strlen(parser.arguments[arg_index].name);
            }
            max_arg_len = MaxOfFour(max_arg_len, short_len, long_len, name_len);
        }
        return max_arg_len + 3;
    }

    void PrintHelpWord(const char* word, int max_arg_len, bool endline = false) {
        int word_len = word ? std::strlen(word) : 0;
        if (word_len == 0) {
            std::cout << "not found";
            word_len = std::strlen("not found");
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
        PrintHelpWord("short", max_arg_len);
        PrintHelpWord("long", max_arg_len);
        PrintHelpWord("description", max_arg_len);
        PrintHelpWord("default", max_arg_len,true);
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
                PrintHelpWord("true", max_arg_len,true);
            } else {
                PrintHelpWord("false", max_arg_len,true);
            }
        }
        PrintLine(max_arg_len, '-', '-');
        std::cout << kHelpArt << std::endl;
    }

    int GetRepeatedCount(ArgumentParser& parser, const char* name) {
        if (name == nullptr) return 0;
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

    bool GetRepeated(ArgumentParser& parser, const char* name, int index, void* value) {
        if (name == nullptr || value == nullptr) return false;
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

    void FreeParserName(ArgumentParser& parser) {
        if (!parser.parser_name) return;
        delete[] parser.parser_name;
        parser.parser_name = nullptr;
    }

    void FreeArgPoles(Argument& arg) {
        delete[] arg.short_flag;
        delete[] arg.long_flag;
        delete[] arg.name;
        delete[] arg.help_message;
    }

    void FreeArgBody(Argument& arg) {
        if (arg.type != kStr) return;
        char** arr = static_cast<char**>(arg.arguments);
        for (int j = 0; j < arg.arguments_size; ++j) {
            delete[] arr[j];
        }
    }

    void FreeArgumentsEnding(Argument& arg) {
        delete[] static_cast<unsigned char*>(arg.arguments);
        arg.arguments = nullptr;
        arg.arguments_cap = arg.arguments_size = 0;
    }

    void FreeArguments(Argument& arg) {
        if (!arg.arguments) return;
        FreeArgBody(arg);
        FreeArgumentsEnding(arg);
    }

    void FreeParserStuff(ArgumentParser& parser) {
        for (int i = 0; i < parser.arguments_size; ++i) {
            auto& arg = parser.arguments[i];
            FreeArgPoles(arg);
            FreeArguments(arg);
        }
    }

    void FreeParserEnding(ArgumentParser& parser) {
        delete[] parser.arguments;
        parser.arguments = nullptr;
        parser.arguments_capacity = parser.arguments_size = 0;
    }

    void FreeParser(ArgumentParser& parser) {
        FreeParserName(parser);
        FreeParserStuff(parser);
        FreeParserEnding(parser);
    }

    bool ShortLongCmp(const Argument& arg, const char* token) {
        bool long_cmp = arg.long_flag ? std::strcmp(token, arg.long_flag) == 0 : false;
        bool short_cmp = arg.short_flag ? std::strcmp(token, arg.short_flag) == 0 : false; 
        return short_cmp || long_cmp;
    }

    bool FlagCmp(const Argument& arg, const char* token) {
        if (arg.type != kFlag) {
            return false;
        }
        if (ShortLongCmp(arg, token)) {
            return true;
        }
        return false;
    }

    bool SetFlag(ArgumentParser& parser, const char* token) {
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            Argument& arg = parser.arguments[arg_index];
            if (FlagCmp(arg, token)) {
                arg.flag_was_set = true;
                *arg.bound_flag = true;
                return true;
            }
        }
        return false;
    }

    bool IsPositional(const Argument& arg) {
        bool type_cmp = arg.type != kFlag;
        bool short_cmp = !arg.short_flag;
        bool long_cmp = !arg.long_flag;
        return type_cmp && short_cmp && long_cmp;
    }

    const char* ReturnValue(const char* inline_value, int& cli_arg_index, int argc, const char* const* argv) {
        if (inline_value) {
            return inline_value;
        }
        if (cli_arg_index + 1 >= argc) {
            return nullptr;
        }
        return argv[++cli_arg_index];
    }

    void SetInlineValue(const char* token, const char*& eq, const char*& end, size_t& name_len) {
        eq = std::strchr(token, '=');
        end = eq ? eq : (token + std::strlen(token));
        name_len = end - token;
    }

    bool IsLongAndSet(const Argument& arg, int& long_arg_index, const char* token, const char* eq, int name_len, int arg_index, const char*& inline_value) {
        if (!arg.long_flag) {
            return false;
        }
        bool input_cmp = std::strncmp(token, arg.long_flag, name_len) == 0;
        if (!input_cmp) {
            return false;
        }
        long_arg_index = arg_index;
        inline_value = eq ? eq + 1 : nullptr;
        return true;
    }

    bool IsShortAndSet(const Argument& arg, const char* token, int& short_arg_index, int arg_index) {
        if (!arg.short_flag) {
            return false;
        }
        if (std::strcmp(token, arg.short_flag) == 0) {
            short_arg_index = arg_index;
            return true;
        }
        return false;
    }

    bool MatchLong(const ArgumentParser& parser, const char* token, int& long_arg_index, const char*& inline_value) {
        const char* eq = nullptr;
        const char* end = nullptr;
        size_t name_len = -1;
        SetInlineValue(token, eq, end, name_len);

        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (IsLongAndSet(arg, long_arg_index, token, eq, name_len, arg_index, inline_value)) {
                return true;
            }
        }
        return false;
    }

    bool MatchShort(const ArgumentParser& parser, const char* token, int& short_arg_index) {
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (IsShortAndSet(arg, token, short_arg_index, arg_index)) {
                return true;
            }
        }
        return false;
    }

    bool MatchPositional(const ArgumentParser& parser, int& pos_arg_count, int& pos_arg_index) {
        if (!parser.arguments) {
            return false;
        }
        int seen_args = 0;
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            if (IsPositional(parser.arguments[arg_index])) {
                if (seen_args == pos_arg_count) {
                    pos_arg_index = arg_index;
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

    void UpdateArgs(Argument& arg) {
        if (arg.arguments_size == arg.arguments_cap) {
            ResizeArgs(arg);
        }
    }

    void SaveFirstValue(Argument& arg, int& v) {
        if (!arg.was_fisrt_set && arg.first_value) {
            std::memcpy(arg.first_value, &v, sizeof(int));
            arg.was_fisrt_set = true;
        }
    }

    void AddValue(Argument& arg, int v) {
        UpdateArgs(arg);
        unsigned char* base = static_cast<unsigned char*>(arg.arguments);
        std::memcpy(base + arg.arguments_size * arg.element_size, &v, sizeof(int));
        ++arg.arguments_size;
    }
    
    bool SaveValue(Argument& arg, int v) {
        if (arg.arguments_size > 0 && !AllowsRepeat(arg)) {
            return false;
        }
        SaveFirstValue(arg, v);
        AddValue(arg, v);
        return true;
    }
    
    bool ValidateValue(Argument& arg, const char* value, int& v) {
        if (!arg.parser_func || !arg.parser_func(&v, value)) {
            return false;
        }
        auto validate = reinterpret_cast<bool (*)(const int&)>(arg.validator);
        if (validate && !validate(v)) {
            return false;
        }
        return true;
    }

    void SaveFirstValue(Argument& arg, float& v) {
        if (!arg.was_fisrt_set && arg.first_value) {
            std::memcpy(arg.first_value, &v, sizeof(float));
            arg.was_fisrt_set = true;
        }
    }
    
    void AddValue(Argument& arg, float v) {
        UpdateArgs(arg);
        unsigned char* base = static_cast<unsigned char*>(arg.arguments);
        std::memcpy(base + arg.arguments_size * arg.element_size, &v, sizeof(float));
        ++arg.arguments_size;
    }
    
    bool SaveValue(Argument& arg, float v) {
        if (arg.arguments_size > 0 && !AllowsRepeat(arg)) {
            return false;
        }
        SaveFirstValue(arg, v);
        AddValue(arg, v);
        return true;
    }

    bool ValidateValue(Argument& arg, const char* value, float& v) {
        if (!arg.parser_func || !arg.parser_func(&v, value)) {
            return false;
        }
        auto validate = reinterpret_cast<bool (*)(const float&)>(arg.validator);
        if (validate && !validate(v)) {
            return false;
        }
        return true;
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

    void AddValue(Argument& arg, const char* v) {
        UpdateArgs(arg);
        char** base = static_cast<char**>(arg.arguments);
        char* copy = new char[std::strlen(v) + 1];
        std::strcpy(copy, v);
        base[arg.arguments_size] = copy;
        ++arg.arguments_size;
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
    
    bool ValidateValue(ArgumentParser& parser, Argument& arg, const char* value) {
        if (std::strlen(value) >= parser.max_arg_len) {
            return false;
        }
        auto validate = reinterpret_cast<bool (*)(const char* const&)>(arg.validator);
        if (validate && !validate(value)) {
            return false;
        }
        return true;
    }

    bool ParseValidateInt(Argument& arg, const char* value) {
        int v = 239;
        bool validate = ValidateValue(arg, value, v);
        if (validate) {
            return SaveValue(arg, v);
        }
        return false;
    }

    bool ParseValidateFloat(Argument& arg, const char* value) {
        float v = 0.239f;
        bool validate = ValidateValue(arg, value, v);
        if (validate) {
            return SaveValue(arg, v);
        }
        return false;
    }

    bool ParseValidateStr(ArgumentParser& parser, Argument& arg, const char* value) {
        bool validate = ValidateValue(parser, arg, value);
        if (validate) {
            return SaveValue(parser, arg, value);
        }
        return false;
    }

    bool ParseValidateSet(ArgumentParser& parser, Argument& arg, const char* value) {
        switch (arg.type) {
            case kInt: return ParseValidateInt(arg, value);
            case kFloat: return ParseValidateFloat(arg, value);
            case kStr: return ParseValidateStr(parser, arg, value);
            default: return false;
        }
    }

    bool FinalArgCheck(const Argument& arg) {
        int nargs = arg.nargs;
        int size = arg.arguments_size;
        if (arg.type == kFlag || nargs == kNargsZeroOrMore) {
            return true;
        } else if (nargs == kNargsOptional && size > 1) {
            return false;
        } else if (nargs == kNargsOneOrMore && size < 1) {
            return false;
        } else if (nargs == kNargsRequired && size != 1) {
            return false;
        }
        return true;
    }

    bool FinalCheck(const ArgumentParser& parser) {
        if (!parser.arguments) {
            return false;
        }
        for (int arg_index = 0; arg_index < parser.arguments_size; ++arg_index) {
            const Argument& arg = parser.arguments[arg_index];
            if (!FinalArgCheck(arg)) {
                return false;
            }
        }
        return true;
    }

    bool HandleFlag(ArgumentParser& parser, const char* token) {
        if (SetFlag(parser, token)) {
            return true;
        }
        return false;
    }

    bool HandleLong(ArgumentParser& parser, int& cli_arg_index, const int argc, const char* const* argv) {
        const char* token = argv[cli_arg_index];
        int long_arg_index = -1;
        const char* inline_value = nullptr;
        if (MatchLong(parser, token, long_arg_index, inline_value)) {
            Argument& arg = parser.arguments[long_arg_index];
            const char* value = ReturnValue(inline_value, cli_arg_index, argc, argv);
            if (!value) {
                return false;
            }
            return ParseValidateSet(parser, arg, value);
        }
        return false;
    }

    bool HandleShort(ArgumentParser& parser, int& cli_arg_index, const int argc, const char* const* argv) {
        const char* token = argv[cli_arg_index];
        int short_arg_index = -1;
        if (MatchShort(parser, token, short_arg_index)) {
            Argument& arg = parser.arguments[short_arg_index];
            const char* value = ReturnValue(nullptr, cli_arg_index, argc, argv);
            if (!value) {
                return false;
            }
            return ParseValidateSet(parser, arg, value);
        }
        return false;
    }

    bool HandlePositional(ArgumentParser& parser, int& cli_arg_index, const char* token, int& pos_arg_count) {
        int pos_arg_index = -1;
        if (MatchPositional(parser, pos_arg_count, pos_arg_index)) {
            Argument& arg = parser.arguments[pos_arg_index];
            if (!ParseValidateSet(parser, arg, token)) {
                return false;
            }
            if (arg.nargs == kNargsRequired || arg.nargs == kNargsOptional) {
                ++pos_arg_count;
            }
            return true;
        }
        return false;
    }

    bool Parse(ArgumentParser& parser, int argc, const char* const* argv) {
        int pos_arg_count = 0;
        for (int cli_arg_index = 1; cli_arg_index < argc; ++cli_arg_index) {
            const char* token = argv[cli_arg_index];
            if (!token) continue;
            if (HandleFlag(parser, token)) continue;
            if (HandleLong(parser, cli_arg_index, argc, argv)) continue;
            if (HandleShort(parser, cli_arg_index, argc, argv)) continue;
            if (!HandlePositional(parser, cli_arg_index, token, pos_arg_count)) return false;
        }
        return FinalCheck(parser);
    }
} // namespace nargparse