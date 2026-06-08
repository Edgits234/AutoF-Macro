//usefull pack:{
#if true
    #include <iostream>// for printing
    #include <cmath>// for std::abs
    #include <cstdlib> // for rand(), srand(), RAND_MAX
    #include <climits> // for UINT_MAX
    #include <chrono>//for the delay function
    #include <thread>//for the delay function
    #include <algorithm> // For std::min
    #include <fstream> // For file manipulations
    void delay(int i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(i));
    }
    long long millis()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    uint64_t micros() {
        auto now = std::chrono::high_resolution_clock::now().time_since_epoch();
        return std::chrono::duration_cast<std::chrono::microseconds>(now).count();
    }
    void println() {
        std::cout<<std::endl;
    }
    template<typename T> void println(T input) {
        std::cout<<input<<std::endl;
    }
    template<typename T, typename... Args> void println(T input, Args... other) {
        std::cout<<input;
        println(other...);
    }
    template<typename T> void print(T input) {
        std::cout<<input;
    }
    template<typename T, typename... Args> void print(T input, Args... other) {
        std::cout<<input;
        print(other...);
    }
    void printbin(int input)
    {
        for(int i = 32; i >= 0; i--)
        {
            print((input & (1 << i)) >> i);
        }
        println();
    }
    template<typename T>
    void printarrayhelper(T array, size_t size)
    {
        for(size_t i = 0; i < size; i++)
        {
            println("[",i,"] = ",array[i]);
        }
    }
    template<typename T>
    void printarrayhelper(T array, size_t size, const char* inBetween)
    {
        if(size > 0)
        {
            print(array[0]);
        }
        
        for(size_t i = 1; i < size; i++)
        {
            print(inBetween);
            print(array[i]);
        }
    }
    #define printarray(x) printarrayhelper(x, sizeof(x) / sizeof(x[0]))
    int random(int min, int max)
    {
        return min + (std::rand() % (max - min + 1));
    }
    unsigned long long factorial(int num)
    {
        unsigned long long output = 1;
    
        for(int i = num; i > 0; i--)
        {
            output *= i;
        }
    
        return output;
    }
    bool strcmp1(const char* s1, const char* s2)
    {
        while((*s1 == *s2))
        {
            s1++;
            s2++;

            if(!(bool)(*s1))
            { 
                return true;
            }
        }

        return false;
    }
    void printlen(const char* str, unsigned int len)
    {
        for(int i = 0; i < len; i++)
        {
            print(str[i]);
        }
    }
    void printlnlen(const char* str, unsigned int len)
    {
        printlen(str, len);
        println();
    }
    //the holy grail of printing functions
    template <typename T>
    void debugHelper(int index, const char* funcInput, T input)
    {
    //find the next comma (or the end char)
    while(funcInput[index] != ',' && funcInput[index] != '\0')
    {
        if(funcInput[index] == ' ')
        {
            index++;
            continue;
        }
        print(funcInput[index]);
        index++;
    }
    
    print(" = ");
    println(input);
    
    index++;
    }

    template <typename T, typename... Args>
    void debugHelper(int index, const char* funcInput, T input, Args... other)
    {
    //find the next comma (or the end char)
    while(funcInput[index] != ',' && funcInput[index] != '\0')
    {
        if(funcInput[index] == ' ')
        {
            index++;
            continue;
        }
        print(funcInput[index]);
        index++;
    }
    
    print(" = ",input,"\n");
    
    //skip the comma for next variable
    index++;
    
    debugHelper(index, funcInput, other...);
    }

    #define LINE_DEBUG println("LINE : ",__LINE__);
    #define debug(...)(debugHelper(0, #__VA_ARGS__, __VA_ARGS__))
    #define DEBUG(...)(debugHelper(0, #__VA_ARGS__, __VA_ARGS__))
    #define sizeofarray(x) (sizeof(x)/sizeof(x[0]))
    #define printerror(...) (println("ERROR in file ",__FILE__," in function ",__func__," at line ",__LINE__,", ",__VA_ARGS__))
    #define MIN(a, b) ((a<b)?(a):(b))
    #define MAX(a, b) ((a>b)?(a):(b))
    #define clearArray(arr, ...) \
    for(int __pAgD67o5 = 0; __pAgD67o5 < sizeofarray(arr); __pAgD67o5++)\
    {\
        arr[__pAgD67o5] = __VA_ARGS__;\
    }
    /**
     * @brief macro that copies arr1 to arr2
     * @param arr1 the array that is getting copied from
     * @param arr2 the destination, where `arr1` is getting copied to
     * @note this macro always chooses the size of the smallest array to copy
     */
    #define copyArray(arr1, arr2) \
    for(int __pAgD67o5 = 0; __pAgD67o5 < MIN(sizeofarray(arr1), sizeofarray(arr2)); __pAgD67o5++)\
    {\
        arr2[__pAgD67o5] = arr1[__pAgD67o5];\
    }
    #define copyString(str1, str2) \
    for(int __pAgD67o5 = 0; __pAgD67o5 < MIN(strlen(str1) + 1, strlen(str2) + 1); __pAgD67o5++) \
    { \
        str2[__pAgD67o5] = str1[__pAgD67o5]; \
    } \
    str2[MIN(strlen(str1), strlen(str2))] = '\0';

    #define LOWERCASE(x) (('A' <= x && x <= 'Z')?('a' - 'A' + x):(x))
    #define UPPERCASE(x) (('a' <= x && x <= 'z')?('A' - 'a' + x):(x))
    #define ISLETTER(x)  ((('a' <= x && x <= 'z')||('A' <= x && x <= 'Z'))?(true):(false))
    #define ISNUMBER(x)  (('0' <= x && x <= '9')?(true):(false))
    long long powi(long base, long exp) {
        long long res = 1;
        for (int i = 0; i < exp; i++) res *= base;
        return res;
    }
    
    unsigned int strlen(const char* str) {
        unsigned int length = 0;
        
        // Loop through the string until the character at index 'length' is \0
        while (str[length] != '\0') {
            length++;
        }
        
        return length;
    }

    int strcmp(const char *s1, const char *s2) {
        while (*s1 && (*s1 == *s2)) {
            s1++;
            s2++;
        }
        // Return the difference in ASCII values
        return *(unsigned char *)s1 - *(unsigned char *)s2;
    }    

    int strcmp(const char* str1, const char* str2, unsigned int len1, unsigned int len2 = UINT_MAX)
    {
    //figure out the length of the corresponding string if not provided
    if(len1 == SIZE_MAX)
    {
        while(str1[len1] != '\0')
        {
        len1++;
        }
    }

    //figure out the length of the corresponding string if not provided
    if(len2 == SIZE_MAX)
    {
        while(str2[len2] != '\0')
        {
        len2++;
        }
    }

    //go through all of the characters inside of the smallest string
    for(unsigned int i = 0; i < MIN(len1, len2); i++)
    {
        //check each characters inside the smallest string, if they aren't equal then output difference of the string
        if(str1[i] != str2[i])
        {
        return str1[i] - str2[i];//Return difference between the incorrect charactersf
        }
    }

    return 0;
    }

    double strToNum(const char* str, size_t len = SIZE_MAX)
    {
        //figure out the length of "str" (the string) if not already been done (if len equals SIZE_MAX)
        if(len == SIZE_MAX)
        {
            len = 0;
            while(str[len] != '\0')
            {
                len++;
            }
        }
        
        //index to go through the number
        unsigned int i = 0;
        int outputIndex = 0;
        int exponent = 0;
        bool dot = false;
        bool negative = 0;

        double num = 0;

        while(true)
        {
            // println("-> '",str[i],"'");

            //skip all leading spaces or separators
            while(i < len && (str[i] == ' ' || str[i] == '\n' || str[i] == ',' || str[i] == '\''))
            {
                // test print println("skipping");
                i++;
                // test print println("-> '",str[i],"'");
            }

            if(i < len && outputIndex == 0 && str[i] == '-')
            {
                negative = 1;
                i++;
                continue;
            }

            //if we reached the end of the string get out of the loop
            if(i >= len)
            {
                // test print println("getting out of loop");
                break;
            }

            //if we saw a dot (indicates decimal number we set dot to true)
            if(str[i] == '.')
            {
                // test print println("saw dot, disabling exponent count");
                dot = true;
                i++;
                continue;
            }

            char c = str[i];
            int digit = 0;
            if('0' <= c && c <= '9')
            {
                digit = c - '0';//get the digit based on the nifty character trick
                // test print println("saw digit, converted to ",digit);

            }else
            {
                //if its not a digit than throw an error and get out of the function
                // println("ERROR, strToNumber function failed, '",str,"' is not a number");
                // return NAN;
                break;
            }

            num += digit * pow(10, -outputIndex);
            // test print println("added ",digit * pow(10, -outputIndex)," to number : ",num);

            outputIndex++;
            i++;
            if(dot == false)
            {
                exponent++;
                // test print println("increased exponent : ",exponent);
            }
        }

        return (1 - 2 * negative) * num * pow(10, exponent - 1);
    }

    template<typename Lambda>
    double strMath(const char* str, int len, Lambda extraWords)
    {
    //figure out the length if it wasn't provided in the input (if len was equal to -1)
    if(len == -1)
    {
        len = 0;
        while(str[len] != '\0')
        {
        len++;
        }

        // println("length is ",len);
    }
    
    const char signs[9]          = {'^','*','/','+','-'};
    const unsigned char order[9] = { 0 , 1 , 1 , 2 , 2 };

    //ignore spaces and parenthesis incompassing the whole string
    while(true)
    {
        //get rid of spaces at the front
        if(str[0] == ' ')
        {
        str += 1;
        len -= 1;
        
        //get rid of spaces at the end
        }else if(str[len - 1] == ' ')
        {
        len -= 1;
        
        //get rid of any parenthesis encompassion the whole string
        }else if(str[0] == '(' && str[len - 1] == ')')
        {

        //check if those parenthesis actually "connect" 
        int parenthesisLevel = 0;
        for(int i = 0; i < len; i++)
        {
            if(str[i] == '(')
            {
            parenthesisLevel += 1;
            }else if(str[i] == ')')
            {
            parenthesisLevel -= 1;
            }
            
            if(i == len - 1)
            {
            //get rid of the thing
            str += 1;
            len -= 2;

            //set parenthesisLevel to 1 to stop it from going out of the loop
            parenthesisLevel = 1;
            break;
            }

            if(parenthesisLevel <= 0)
            {
            break;
            }
        }

        //parenthesisLevel is set to zero if we found inside of the string a parenthesis below or equal to zero
        if(parenthesisLevel == 0)
        {
            //go outside of the loop
            break;
        }
        }else
        {
        //if none of the stuff was done, then get out of the loop
        break;
        }
    }

    print("str math -> '");
    for(int i = 0; i < len; i++)
    {
    print(str[i]);
    }
    println("'");

    //make a variable to remember if we ever found a operator (if we didn't then its probably just a normal number)
    bool foundAnySigns = false;

    //go through all possible order values 0-255
    for(int i = 255; i >= 0; i--)
    { 
        //start out default at parenthesis level 0, increase when ")", decrease when "("
        int parenthesisLevel = 0;

        //go through all of the string BACKWARDS checking to find a sign with order "i"
        for(int j = len - 1; j >= 0; j--)
        {
        if(str[j] == ')')
        {
            parenthesisLevel += 1;
        }else if(str[j] == '(')
        {
            parenthesisLevel -= 1;
        }

        if(parenthesisLevel == 0)
        {
            //go through all of the signs with that order (order "i")
            for(int k = 0; k < (int)(sizeofarray(order)); k++)
            {
            //this plays for all signs that have order "i"
            if(order[k] == i)
            {

                //if the str character at index "j" is the same as the sign character indexed by "k" inside of the signs array
                if(str[j] == signs[k])
                {
                //found the last operation to do at index "j" of str!!!


                bool success = false;
                {
                    //go back from the point where we found the symbol
                    int l = j - 1;
                    while(0 <= l)
                    {
                        //if we find something that is not a space or a sign then we found the number in between and its good, but if we hit a sign first then its a fail
                        if(str[l] != ' ')
                        {
                            success = true;

                            for(int n = 0; n < (int)(sizeofarray(signs)); n++)
                            {
                                if(str[l] == signs[n])
                                {
                                    success = false;
                                    break;
                                }
                            }

                            break;
                        }

                        l--;
                    }
                }

                //if we didn't find any number in between both signs then we forget about this
                if(success == false)
                {
                    println("didn't find any number to the left of index : ",j);
                    break;
                }


                //if we have nothing to the left its probably a negative number so skip it
                if(j == 0 && str[j] == '-')
                {
                    return -strMath(str + j + 1, len - j - 1, extraWords);
                }

                // do strMath for the left and right part of the operation
                double left = strMath(str, j, extraWords);
                double right = strMath(str + j + 1, len - j - 1, extraWords);
                double result = 0;

                //IMPORTANT NOTE : EXCEPTION FOR NEGATIVE NUMBER, IF THERE ISN'T ANYTHING TO THE LEFT OF THE NUMBER THEN WE DO THE WEIRD NINJUTS BULLSHIT NEGATIVE NUMBER!!!!

                //do the right mathematical operation based on what str[j] is equal
                if      (str[j] == '+')
                {
                    print("doing : ",left," + ",right," = ");
                    result = left + right;
                    println(result);
                }else if(str[j] == '-')
                {
                    print("doing : ",left," - ",right," = ");
                    result = left - right;
                    println(result);
                }else if(str[j] == '*')
                {
                    print("doing : ",left," * ",right," = ");
                    result = left * right;
                    println(result);
                }else if(str[j] == '/')
                {
                    print("doing : ",left," / ",right," = ");
                    result = left / right;
                    println(result);
                }else if(str[j] == '^')
                {
                    print("doing : ",left," ^ ",right," = ");
                    result = pow(left, right);
                    println(result);
                }
                
                return result;
                } 
            }
            }
        } 
        }
    }

    //if we didn't find any signs then its probably just a number (check len bigger than zero to make sure we aren't working with a empty string)
    if(len > 0 && foundAnySigns == false)
    {
        //check before sending to strToNum function if it has any non number characters
        for(int i = 0; i < len; i++)
        {
        //if its not a number
        if((str[i] < '0' || '9' < str[i]) && str[i] != '-' && str[i] != ' ')
        {
            

            //this part also catches function, implement algorithm to catch "sqrt(...)" function, get what the insides of the function equal to and perform sqrt on the insides
            int j = 0;
            while(j < len)
            {
                if(ISLETTER(str[j]))
                {
                    int start = j;
                    while(str[j] != '(' && j < len)
                    {
                        j++;
                    }

                    int end = j - 1;

                    j++;//incraese one more so that it starts inside of the parenthesis

                    int fnLen = end - start + 1;
                    const char* fnStr = str + start;
                    
                    while(fnStr[0] == ' ')
                    {
                        fnStr += 1;
                    }

                    while(fnStr[fnLen - 1] == ' ')
                    {
                        fnLen -= 1;
                    }

                    print("fn name is \"");
                    printlen(fnStr, fnLen);
                    println("\"");

                    {

                        int j = start + fnLen + 1; 
                        
                        start = j;
                        
                        int nofparenthesis = 1;
                        while(nofparenthesis >= 1 && j < len)
                        {
                            
                            if(str[j] == '(')
                            {
                                nofparenthesis += 1;
                            }else if(str[j] == ')')
                            {
                                nofparenthesis -= 1;
                            }

                            j++;
                        }
                        j--;

                        end = j - 1;

                        int inputLen = end - start + 1;
                        const char* inputStr = str + start;
                    
                        print("fn input is \"");
                        printlen(inputStr, inputLen);
                        println("\", doing string math on it");

                        if(strcmp(fnStr, "sqrt", fnLen) == 0)
                        {
                            double fnInput = strMath(inputStr, inputLen, extraWords);
                            double result  = sqrt(fnInput);
                            println("doing : sqrt(",fnInput,") = ",result);
                            return result;
                        }

                    }
                }

                j++;
            }

            return extraWords(str, len);

            return NAN;
        }
        }

        return strToNum(str, len);
    }


    println("didn't find anything");
    return NAN;
    }

    double strMath(const char* str, int len = -1)
    {
        auto empty_lambda = [](const char* str, int len) -> double 
        {
            println("automatically went to lambda");
            printlnlen(str, len);
            return NAN;
        };

        return strMath(str, len, empty_lambda);
    }

    //============= CUSTOM CLASS TO STORE LAMBDAS =============//

    //create a standart struct where you create two types
    template<typename A, typename B>
    struct is_same
    {
        //value inside is false because the two types are different
        static const bool value = false;
    };

    //C++ is going to choose this more specific version when the two types are both the same
    template<typename A>
    struct is_same<A, A>//specify template (a bit like overloading function but for classes instead)
    {
        static const bool value = true;//value inside is true because they are the same
    };

    //create a weird template where Condition is a boolean (boolean not a type), and where you are telling c++ that Type is not a valid type
    template<bool Condition, typename Type = void>
    struct enable_if
    {
        
    };

    template<typename Type>
    struct enable_if<true, Type>
    {
        typedef Type type;
    };


    template<typename Return, typename... Args>
    class BaseCallable
    {
        public:

        //virtual call command (this is so the compiler remembers that call exists so it can call LambdaCallable's call function without having to deal with the custom Lambda)
        virtual Return call(Args... args) = 0;

        //virtual clone function (so calls the LambdaCallable clone function to clone the LambdaCallable)
        virtual BaseCallable* clone() = 0;
        
        //virtual destructor because we want the destructor to destruct idk
        virtual ~BaseCallable(){}
    };

    template<typename Lambda, typename Return, typename... Args>
    class LambdaCallable : public BaseCallable<Return, Args...>
    {
        public:

        //store the lambda
        Lambda lambda;

        //clone function to (clones the lamdba too)
        LambdaCallable* clone()
        {
            return new LambdaCallable<Lambda, Return, Args...>(lambda);
        }

        //link call function with the actuall lambda
        Return call(Args... args)
        {
            //call operator()() with specified args and return specified Return type
            return lambda(args...);
        }

        //constructor that copies the to lambda
        LambdaCallable(const Lambda& lambda) : lambda(lambda) // copy constructor (COPY lambda to LambdaCallable::lambda variable)
        {

        }
    };

    //super sofisticated line tracker to track lines even for operator= one argument thing
    template<typename T>
    struct LineTracker
    {
        T value;
        int line;
        const char* file;
        
        //constructor that translates any type into a line tracker but secretly also stores the line and files
        LineTracker(T input, int line1 = __builtin_LINE(), const char* file1 = __builtin_FILE()) :
        value(input),
        line(line1),
        file(file1)
        {}
    };

    template<typename Return, typename... Args>
    class Function
    {
        public:

        //this type is literally just here for the line number
        struct AVerySpecificTypeForAVerySpecificProblem{};

        //variable that points to a LambdaCallable disguised as a BaseCallable because we can't set the type of the lambda at compile time
        BaseCallable<Return, Args...>* lambdaCallable = nullptr;

        //std::is_same<A, B>
        //std::enable_if<condition, type>

        //weird structs that check compile time if its a function so that it doesn't accidentally choose a function
        template<typename T>
        struct is_Function
        {
            //create a static const variable to be able to index with :: (bcs static = only one in memory so can index easly idk)
            static const bool value = false;
        };

        //specific template if its a Function type with any Return type and any arguments I guess
        template <typename R, typename... A>
        struct is_Function<Function<R, A...>>
        {
            //static const variable to easly index when using it I guess
            static const bool value = true;
        };
        


        //Function constructor that sets the lambda but not a Function
        template<typename Lambda> //second typename has no name and default argument is either set to void or not set depening on compile time computed types
        Function(Lambda& lambda, typename enable_if<!is_Function<Lambda>::value, void>::type* = nullptr)
        {
            //dynamic memory allocation for a LambdaCallable object that we are going to store disguised as a BaseCallable to be able to call it
            lambdaCallable = new LambdaCallable<Lambda, Return, Args...>(lambda);
        }

        
        //constructor for functions that don't have the same template as this Function class
        template<typename Lambda>
        Function(Lambda& function, typename enable_if<is_Function<Lambda>::value, void>::type* = nullptr, int line = __builtin_LINE(), const char* file = __builtin_FILE())
        {
            println("ERROR line ",line," in ",file,", tried setting a Function class to another Function class with different Return type or Arguments");
        }

        //Function constructor to copy another Function with same template
        Function(const Function<Return, Args...>& function)
        {
            //if we are copying ourself, shouldn't happen because constructor but who knows, we don't do anything
            if(this == &function) return;

            //if the function we are copying has a lambdaCallable associated with it
            if(function)
            {
                //set lambdaCallable to a clone of the lambdaCallable of the function
                lambdaCallable = function.lambdaCallable->clone();
            }
        }

        //Function constructor (same as default constructor, for nullptr)
        Function(void* ptr)
        {
            if(ptr != nullptr)
            {
                println("ERROR line ",__LINE__,", function was set to a pointer other than nullptr, this is not supposed to happen (this constructor might be running instead of another correct one)");
            }
        }

        //default function constructor if you wish to set the lambda afterwards
        Function(){}

        //set a new lambda (ONLY IF ITS A FUNCTION)
        template<typename Lambda>
        typename enable_if<!is_Function<Lambda>::value, void>::type //if its a function we set a type, if its not we set a weird type that doesn't work so C++ compiler leaves us the heck alone
        operator=(const Lambda& lambda)
        {
            //destroy the previous lambda pointer storage variable (if available and not nullptr)
            if(lambdaCallable != nullptr)
            {
                delete lambdaCallable;
            }

            //dynamic memory allocation for a new LambdaCallable object
            lambdaCallable = new LambdaCallable<Lambda, Return, Args...>(lambda);
        }


        //give out error because trying to set Function to another Function with different arguements / return type
        template<typename Lambda>
        typename enable_if<is_Function<Lambda>::value, void>::type //if its a function we set a type, if its not we set a weird type that doesn't work so C++ compiler leaves us the heck alone
        operator=(LineTracker<Lambda> function)
        {
            println("ERROR line ",function.line," in ",function.file,", tried setting a Function class to another Function class with different Return type or Arguments");
        }

        //copy another Function with same template
        void operator=(const Function<Return, Args...>& function)
        {
            //if we are copying ourself, shouldn't happen because constructor but who knows, we don't do anything
            if(this == &function) return;
        
            //delete this current lambda (we are going to replace it)
            if(lambdaCallable != nullptr)
            {
                //remove lambdaCallable from memory
                delete lambdaCallable;

                //set lambdaCallable to nullptr (the function we are copying might not have a lambda associated with it, in that case we are essentially copying an empty function and so its important we set the pointer to nullptr so the code knows that this lambdaCallable isn't linked yet)
                lambdaCallable = nullptr;
            }

            //if the function we are copying has a lambdaCallable associated with it
            if(function)
            {
                //set lambdaCallable to a clone of the lambdaCallable of the function
                lambdaCallable = function.lambdaCallable->clone();
            }
        }

        //this is to play the function, does lineTracker on every element
        template<typename Dummy = void, typename = typename enable_if<sizeof...(Args) >= 1 && is_same<Dummy, void>::value, void>::type>
        Return operator()(LineTracker<Args>... args)
        {
            if(lambdaCallable == nullptr)
            {
                int line = 0;
                const char* file = nullptr;

                //expand the args pack and set the line to the first packs
                int dummy[] = 
                {
                    (
                        //set line and file to the recorded line and file
                        (line = args.line, file = args.file), 

                        //then we set the number in the dummy array to zer anyways
                        0

                    //expand args pack
                    )...
                };


                /*
                
                
                
                (int)((line == ((int)0)) ? (line = args.LineTracker<T>::line), (file = args.LineTracker<T>::file) : ((int)0)), ((int)0)
                
                
                
                
                */

                //so we don't get unused dummy variaible warning
                (void)(dummy);

                println("ERROR line ",line," in ",file,", the Function call with \"()\" was impossible because Function wasn't set to any lambdas        tip : to check if a Function has been set (to a lambda) just check if the object itself is true or false (EX: \"Function<void, void> fn; if(fn){/*function has been set*/}else{/*function was not set*/}\")");
                while(true);
            }

            return (*lambdaCallable).call(args.value...);
        }

        template<typename Dummy = void, typename = typename enable_if<sizeof...(Args) == 0 && is_same<Dummy, void>::value, void>::type>
        Return operator()(AVerySpecificTypeForAVerySpecificProblem dummy = {}, int line = __builtin_LINE(), const char* file = __builtin_FILE())
        {
            if(lambdaCallable == nullptr)
            {
                println("ERROR line ",line," in ",file,", the Function call with \"()\" was impossible because Function wasn't set to any lambdas        tip : to check if a Function has been set (to a lambda) just check if the object itself is true or false (EX: \"Function<void, void> fn; if(fn){/*function has been set*/}else{/*function was not set*/}\")");
                while(true);
            }

            return (*lambdaCallable).call();
        }

        
        //checking boolean value of this object will return if it has been assigned a lambda to or not (if the Function has been set)
        operator bool() const
        {
            //if lambdaCallable is a nullptr it means it hasn't been assigned to (so we check if isn't a nullptr)
            return lambdaCallable != nullptr;
        }

        //Destructor to destroy the dynamically allocated lambda pointer / call linker class
        ~Function()
        {
            //if the lambda Callable exists, delete it
            if(lambdaCallable != nullptr)
            {
                //destroy the lambda pointer storage variable thingy because Function object is getting destroyed (would cause memory leaks if we didn't delete)
                delete lambdaCallable;
            }
        }
        
    };

    //============= CUSTOM CLASS TO STORE LAMBDAS =============//

    uint64_t total_time_taken_up = 0;
    /**
     * @brief function to find text in other text with custom end characters
     * @param text the text you want to search in
     * @param find the text you want to find
     * @param find_i the index where you want to search at
     * @param custom_end input a normal string with all of the characters you want to include as safe ending characters, if it found the specific text and after it was a character in your list than its going to allow it, else not. set to nullptr to include all
     * @param exclude_end affects custom_end whether to exclude or include the custom strings (include meaning characters you put in custom string will be safe characters while exclude means that any character you put is unsafe)
     * @param custom_start input a normal string with all of the characters you want to include as safe starting characters, if it found the specific text and after it was a character in your list than its going to allow it, else not. set to nullptr to include all (defaults to including all)
     * @param exclude_start affects custom_start whether to exclude or include the custom strings (include meaning characters you put in custom string will be safe characters while exclude means that any character you put is unsafe)
     * @retval returns a boolean representing if the two strings are the same
     */
    bool checkstr(const char* text, const char* find, int find_i = 0, bool ignore_case = 0, const char* custom_end = " ", bool exclude_end = false, const char* custom_start = nullptr, bool exclude_start = false)
    {
        //exclude if the start characters don't match
        if(custom_start == nullptr || text[find_i] == '\0')
        {
            //do nothing
        }else
        {
            if(exclude_start)
            {
                //bound check, if we are currently at index 0 there is no point in searching one index before as there is no characters (we know its going to work)
                if((find_i - 1) >= 0)
                {
                    int j = 0;
                    while(custom_start[j] != '\0')
                    {
                        //check if the thing right after the word is an allowed character
                        if(text[find_i - 1] == custom_start[j]) 
                        {
                            return false;
                        }
                        j++;
                    }
                }

            }else
            {
                //bound check, if we are currently at index 0 there is no point in searching one index before as there is no characters (we know its going to work)
                if((find_i - 1) >= 0)
                {
                    bool success = false;
                    int j = 0;
                    while(custom_start[j] != '\0')
                    {
                        //check if the thing right after the word is an allowed character
                        if(text[find_i - 1] == custom_start[j]) 
                        {
                            success = true;
                            break;
                        }
                        j++;
                    }
                    
                    //if we didn't succeed in finding any of the characters then return false checkstr failed
                    if(!success)
                    {
                        return false;                    
                    }
                }
            }
        }


        //go through the find string because we want to find it inside of the bigger string (it only checks if its at the start)
        int i = 0;
        while(find[i] != '\0')
        {
            //if the characters at the same index are not the same then the strings are not the same, return false
            if(ignore_case)
            {
                if(strcmp(find, "rightarrow") == 0) println((char)UPPERCASE(text[find_i + i])," == ",(char)UPPERCASE(find[i]));
                if(UPPERCASE(text[find_i + i]) != UPPERCASE(find[i]))
                {
                    return false;
                }
            }else
            {
                if(text[find_i + i] != find[i]) 
                {
                    return false;
                }
            }

            i++;
        }

        if(custom_end == nullptr || text[find_i + i] == '\0')
        {
            return true;
        }else
        {
            if(exclude_end)
            {
                int j = 0;
                while(custom_end[j] != '\0')
                {
                    //check if the thing right after the word is an allowed character
                    if(text[find_i + i] == custom_end[j]) 
                    {
                        return false;
                    }
                    j++;
                }
                return true;
            }else
            {
                int j = 0;
                while(custom_end[j] != '\0')
                {
                    //check if the thing right after the word is an allowed character
                    if(text[find_i + i] == custom_end[j]) 
                    {
                        return true;
                    }
                    j++;
                }
                return false;
            }
        }
    }

        
    /**
     * @brief function that gets the current line based on provided index and global input string variable (counts the number of \n characters before the index)
     * @param i the provided index where the code is going to base its search on
     */
    int get_line(const char* input, int i)
    {
        //count the number of new line characters before the index
        int n_of_new_line_char = 0;
        int j = i;
        while(j >= 0)
        {
            //if found a new line character increase the counter
            if(input[j] == '\n')
            {
                n_of_new_line_char++;
            }

            j--;
        }

        //return 1 + the number of new line characters since line 1 starts at number of char 0
        return 1 + n_of_new_line_char;
    }

    /**
     * @brief function that gets the current character of the current line based on provided index and global input string variable (counts the number of characters between current index and last new line)
     * @param i the provided index where the code is going to base its search on
     */
    int get_char(const char* input, int i)
    {
        //find the last new line character
        int last_new_line_char = i;
        while(input[last_new_line_char] != '\n' && last_new_line_char >= 0)
        {
            last_new_line_char--;
        }

        //return the difference between current index "i" and the index of the last new line character (finds the number of characters between them)
        return i - last_new_line_char;
    }

    /**
     * @brief function to visually show where index "i" is
     *
     * #### Example:
     * 
     * `this is the string`
     * 
     * `­ ­ ­ ­ ­ ­ ­ ­ ­ ­ ^ ­ ­ ­ ­ ­ ­ ­`
     * 
     * @param i the index
     * @param input the string

    */
    void display_info(const char* input, int i, int iend = -1)
    {
        if(iend == -1)
        {
            iend = i;
        }
        
        //print the last line {
        #if true
        
            //find the last new line character
            int last_new_line_char = i;
            while(input[last_new_line_char] != '\n' && last_new_line_char >= 0)
            {
                last_new_line_char--;
            }

            //find the next new line character
            int next_new_line_char = i;
            while(input[next_new_line_char] != '\n' && input[next_new_line_char] != '\0')
            {
                next_new_line_char++;
            }

            //print everything that is in between those two characters
            for(int j = last_new_line_char + 1; j <= next_new_line_char - 1; j++)
            {
                if(input[j] == '\0')
                {
                    print("\\0");
                }else
                {
                    print(input[j]);
                }
            }

            //print a new line to end this printed line
            println();

        #endif
        //}
        
        //display a little arrow to point where we saw the supposed keyword {
        #if true

            //print all required spaces before the little arrow
            for(int j = last_new_line_char + 1; j < MIN(i, iend); j++)
            {
                print(" ");
            }

            if(i == iend)
            {
                //print the little arrow and new line
                println("^");
            }else
            {
                //print a range 
                print("[");
                
                //print all required spaces before the little arrow
                for(int j = MIN(i, iend) + 1; j < MAX(i, iend) - 1; j++)
                {
                    print("#");
                }

                //print a range 
                println("]");
            }
            

        #endif 
        //}
    }

    /**
     * @brief takes a c-string (character array) and pushes/moves all elements from index to the end by the desired amount
     * @param str the c-string (character array) you want to modify
     * @param size the size of the c-string (character array) you want to modify (a size of -1 can be attributed to skip size checking all together)
     * @param i the index at which you start to push (index `i` is included in the push)
     * @param push_by the amount that all values from `i` to end get pushed by
     * @note your character array must be able to fit the pushed back characters, (your string has to be at be able to accomodate `push_by` amount of extra characters)
     */
    void push_h(char* str, int size, int i, int push_by, int line = __builtin_LINE(), const char* file = __builtin_FILE())
    {
        size--;//technically the real size of a string because you need to fit the nullcharacter at the end
        int end   = strlen(str) - 1; //index of the nullcharacter (included in the move)
        int start = 0;           //index of the start character (always 0 for C++)
        
        if(push_by < 0)
        {
            i -= push_by; //adjust to make push delete stuff at the index and going to the right instead of going to the left
            
            //print a detailed error if we know the push by is going to fail
            if(size != -1 && (end + push_by) >= size)
            {
                //print an error message with details about the line where it happent
                println("ERROR line ",line," in ",file,", tried to move ",end," to ",end + push_by," (which is out of the range of the array), range of possible indexes are [",start,"-",size - 1,"] (this error happens for indexes ",size - push_by,"-",end," or ",end - size + push_by + 1," times)");
            }

            // going from (end) to (i) moving everything to the left by `push_by`amount
            for (int j = (i); j <= (end); j++)
            {
                //if move is in a valid range
                if(size == -1 || (j + push_by) < size)
                {
                    //displace the data
                    str[j + push_by] = str[j];
                }
            }

            //add the nullcharacter at the end of the string
            str[end + 1 + push_by] = '\0';
        }else
        {
            //print a detailed error if we know the push by is going to fail
            if(size != -1 && (end + push_by) >= size)
            {
                //print an error message with details about the line where it happent
                println("ERROR line ",line," in ",file,", tried to move ",end," to ",end + push_by," (which is out of the range of the array), range of possible indexes are [",start,"-",size - 1,"] (this error happens for indexes ",size - push_by,"-",end," or ",end - size + push_by + 1," times)");
            }

            /* going from (end) to (i) moving everything to the left by `push_by`amount

            Example of what this code is doing :

            "I am a string and I want to be pushed back"
            ^                                        ^
            start                                    end

            lets say that push_by was 5;

            push_by = 5;

            "I am a string and I want to be pushed back"
                                                    ^   ^
                                            move this   over there
            
            "I am a string and I want to be pushed bac "  k
                                                    ^   ^
                                            move this   over there

            "I am a string and I want to be pushed ba  " ck
                                                    ^   ^
                                            move this   over there

                            and etc.. until you reach the index you want to stop at
            
                            
            */
            for (int j = (end); j >= (i); j--)
            {
                //if move is in a valid range
                if(size == -1 || (j + push_by) < size)
                {
                    //displace the data
                    str[j + push_by] = str[j];
                }
            }

            //add the nullcharacter at the end of the string
            str[end + 1 + push_by] = '\0';
        }
    }

    #define push(str, i, push_by) (push_h(str, sizeofarray(str), i, push_by))

    std::string readfile(const char* filePath)
    {
        std::ifstream file(filePath);

        if(!file.is_open()) {
            // file doesn't exist or can't be opened
            std::cout << "error couldn't read file!" << std::endl;
            return "";
        }

        // whole file into one string
        std::string output((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());

        file.close();

        return output;
    }
    void setfile(const char* filePath, std::string str)
    {
        //test writing to file 

        std::ofstream file(filePath);

        if(!file.is_open()) {
            // file doesn't exist or can't be opened
            std::cout << "error couldn't open file !" << std::endl;
            return;
        }
        
        file << str;

        file.close();
    }

    long long recorded_time[10];
    long long recorded_index = 0;
    void ts(int line = __builtin_LINE(), const char* file = __builtin_FILE())
    {
        if(0 <= recorded_index && recorded_index < sizeofarray(recorded_time)) {
            recorded_time[recorded_index] = millis();
            recorded_index++;
        }else if(0 <= recorded_index && sizeofarray(recorded_time) <= recorded_index) {
            println("ERROR line ",line," in ",file,", maximum of time saves (",sizeofarray(recorded_time),") got reached (",recorded_index,"), cannot add a time save");
            recorded_index++;
        }else if (recorded_index < 0 && recorded_index < sizeofarray(recorded_time)) {
            println("ERROR line ",line," in ",file,", minimum of time saves (",0,") got reached (",recorded_index,"), cannot add a time save");
            recorded_index++;
        }
    }

    long long te(int line = __builtin_LINE(), const char* file = __builtin_FILE())
    {
        recorded_index--;
        if(0 <= recorded_index && recorded_index < sizeofarray(recorded_time)) {
            return millis() - recorded_time[recorded_index];
        }else if(0 <= recorded_index && sizeofarray(recorded_time) <= recorded_index) {
            println("ERROR line ",line," in ",file,", ts() got called too many times");
            return -1;
        }else if (recorded_index < 0 && recorded_index < sizeofarray(recorded_time)) {
            println("ERROR line ",line," in ",file,", te() got called too many times");
            return -1;
        }else {
            println("ERROR line ",line," in ",file,", unknown error, sorry to dissapoint :(");
            return -1;
        }
    }
    
    uint64_t recorded_time_us[10];
    uint64_t recorded_index_us = 0;
    void tus(int line = __builtin_LINE(), const char* file = __builtin_FILE())
    {
        if(0 <= recorded_index_us && recorded_index_us < sizeofarray(recorded_time_us)) {
            recorded_time_us[recorded_index_us] = micros();
            recorded_index_us++;
        }else if(0 <= recorded_index_us && sizeofarray(recorded_time_us) <= recorded_index_us) {
            println("ERROR line ",line," in ",file,", maximum of time saves (",sizeofarray(recorded_time_us),") got reached (",recorded_index_us,"), cannot add a time save");
            recorded_index_us++;
        }else if (recorded_index_us < 0 && recorded_index_us < sizeofarray(recorded_time_us)) {
            println("ERROR line ",line," in ",file,", minimum of time saves (",0,") got reached (",recorded_index_us,"), cannot add a time save");
            recorded_index_us++;
        }
    }

    uint64_t tue(int line = __builtin_LINE(), const char* file = __builtin_FILE())
    {
        recorded_index_us--;
        if(0 <= recorded_index_us && recorded_index_us < sizeofarray(recorded_time_us)) {
            return micros() - recorded_time_us[recorded_index_us];
        }else if(0 <= recorded_index_us && sizeofarray(recorded_time_us) <= recorded_index_us) {
            println("ERROR line ",line," in ",file,", ts() got called too many times");
            return -1;
        }else if (recorded_index_us < 0 && recorded_index_us < sizeofarray(recorded_time_us)) {
            println("ERROR line ",line," in ",file,", te() got called too many times");
            return -1;
        }else {
            println("ERROR line ",line," in ",file,", unknown error, sorry to dissapoint :(");
            return -1;
        }
    }
    
#endif//}
