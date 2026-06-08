
#if true


#define              N_OF_STRINGS 85
#define            PRINT_ANYTHING  0
#define       PRINT_ALL_VARIABLES  0
#define PRINT_MORE_DETAILS_PLEASE  0
#define       PRINT_ERRORS_PLEASE  0
#define  PRINT_PARSED_FILE_PLEASE  1
#define           EXTRA_NEW_LINES  0

//toolkit includes multiple functions, the ones used in this code are mainly checkstr, print and println
#include <toolkit.h>

//the input string {
#if true

const char* input;

#endif
//}

struct DoubleIndex
{
    int is;
    int ie;
};

int n_of_strings = 0;

int         string_index = 0;
DoubleIndex string_pos[N_OF_STRINGS];

char output[200000 + N_OF_STRINGS * 3];

int        i              = 0;
int        parenth_level  = 0;
int        bracket_level  = 0;
int        brace_level    = 0;
uint8_t    long_comment   = 0;
uint8_t    line_comment   = 0;
uint8_t    string         = 0;
uint8_t    character      = 0;
uint8_t    found_print    = 0;
uint8_t    found_println  = 0;


//forward definition{
#if true
void update_parser(const char* input        ,
                   int&        i            ,
                   int&        parenth_level,
                   int&        bracket_level,
                   int&        brace_level  ,
                   uint8_t&    long_comment ,
                   uint8_t&    line_comment ,
                   uint8_t&    string       ,
                   uint8_t&    character    ,
                   uint8_t&    found_print  ,
                   uint8_t&    found_println);
#endif
//}

//specific struct for output of search_for_string
struct FoundString
{
    bool found_string   ;
    int  start_of_string;
    int  end_of_string  ;
};

FoundString search_for_string(const char* input          ,
                              int&        i1             ,
                              int         parenth_level  ,
                              int         bracket_level  ,
                              int         brace_level    ,
                              int&        parenth_level1 ,
                              int&        bracket_level1 ,
                              int&        brace_level1   ,
                              uint8_t&    long_comment1  ,
                              uint8_t&    line_comment1  ,
                              uint8_t&    string1        ,
                              uint8_t&    character1     ,
                              uint8_t&    found_print1   ,
                              uint8_t&    found_println1 )
{
    //assume a string is next, search for it {
    #if true

    bool found_string    = false;
    int  start_of_string = 0    ;
    int  end_of_string   = 0    ;

    if(input[i1] != '\0' && (input[i1 + 1] == ')' || input[i1 + 1] == ',') && parenth_level1 == parenth_level + 1 && !long_comment1 && !line_comment1 && !string1 && !character1)
    {
        #if PRINT_MORE_DETAILS_PLEASE
            println("Didn't find string (early parenthesis ')' or comma ',') at index ",i1 + 1," (line:",get_line(input, i1 + 1)," char:",get_char(input, i1 + 1),")");
            display_info(input, i1 + 1);
        #endif

        //get out of the loop (didn't find a string)
        found_string = false;
    }else
    {

        //skip current index (we were at a comma / parenthesis we don't want to register it)
        i1++;

        //search further until we either find something other than a space/new line/backslash or we find a string or another comma
        while(input[i1] != '\0')
        {
            //update the parser, let it work its magic
            update_parser(input         ,
                          i1            ,
                          parenth_level1,
                          bracket_level1,
                          brace_level1  ,
                          long_comment1 ,
                          line_comment1 ,
                          string1       ,
                          character1    ,
                          found_print1  ,
                          found_println1);

            //if we didn't find a space when there is supposed to be one (when we aren't in some kind weired comment)
            if(input[i1] != ' ' && input[i1] != '\t'&& input[i1] != '\n' && input[i1] != '\\' && !long_comment1 && !line_comment1 && !string1)
            {
                #if PRINT_MORE_DETAILS_PLEASE
                    println("Didn't find string in argument due to none empty character ' ' or '\n' or '\\' at index ",i1," (line:",get_line(input, i1)," char:",get_char(input, i1),")");
                    display_info(input, i1);
                #endif

                //get out of the loop (didn't find a string)
                found_string = false;
                break;

            //prematurely find a comma next (we don't want to be at the comma or else we'd have to go back in time to get out of this while loop and let the code handle finding the next parenthesis)
            }else if(input[i1] != '\0' && (input[i1 + 1] == ')' || input[i1 + 1] == ',') && parenth_level1 == parenth_level + 1 && !long_comment1 && !line_comment1 && !string1 && !character1)
            {
                #if PRINT_MORE_DETAILS_PLEASE
                    println("Didn't find string (early parenthesis ')' or comma ',') at index ",i1 + 1," (line:",get_line(input, i1 + 1)," char:",get_char(input, i1 + 1),")");
                    display_info(input, i1 + 1);
                #endif

                //get out of the loop (didn't find a string)
                found_string = false;
                break;
            }

            //if we found a string
            if(string1)
            {
                //store the start of the string (currently at the start)
                start_of_string = i1;

                #if PRINT_MORE_DETAILS_PLEASE
                    println("start of string");
                    display_info(input, start_of_string);    
                #endif

                if(input[i1] != '\0')
                {
                    //go to the end of the string
                    while(string1)
                    {
                        //update the index
                        i1++;

                        if(input[i1] == '\0')
                        {
                            break;
                        }

                        //update the parser, let it work its magic
                        update_parser(input         ,
                                    i1            ,
                                    parenth_level1,
                                    bracket_level1,
                                    brace_level1  ,
                                    long_comment1 ,
                                    line_comment1 ,
                                    string1       ,
                                    character1    ,
                                    found_print1  ,
                                    found_println1);
                    }   
                }
                
                //if we are at the end end (string didn't have a real end get out)
                if(input[i1] == '\0')
                {
                    #if PRINT_ERRORS_PLEASE
                        println("ERROR line ",__LINE__,", string did not have an end (reached end of input string)");
                        display_info(input, start_of_string);
                    #endif

                    break;
                }

                //store the end of the string (skipped to the end so current index)
                end_of_string = i1;

                #if PRINT_MORE_DETAILS_PLEASE
                    println("end of string");
                    display_info(input, end_of_string);
                #endif

                //success variable to note if we found something (false) or nothing (true) after the string we just found (basically if we succeeded in finding a valid string)
                int success = false;

                //if we forsee a parenthesis end we might want to get out of the loop early to make sure we don't miss it
                if(input[i1] != '\0' && (input[i1 + 1] == ')' || input[i1 + 1] == ',') && parenth_level1 == parenth_level + 1 && !long_comment1 && !line_comment1 && !string1 && !character1)
                {
                    #if PRINT_MORE_DETAILS_PLEASE
                        println("Found string nothing was after it (success) at index ",i1," (line:",get_line(input, i1)," char:",get_char(input, i1),")");
                        display_info(input, i1);
                    #endif
                    
                    success = true;
                    found_string = true;
                    break;

                }else
                { 

                    //increase the index to skip the current comma or start of parenthesis
                    i1++;

                    //before we add F() macro we need to check forward to see that there isn't anything after the string
                    while(input[i1] != '\0')
                    {
                        //update the parser, let it work its magic
                        update_parser(input         ,
                                      i1            ,
                                      parenth_level1,
                                      bracket_level1,
                                      brace_level1  ,
                                      long_comment1 ,
                                      line_comment1 ,
                                      string1       ,
                                      character1    ,
                                      found_print1  ,
                                      found_println1);

                        //if we forsee a parenthesis end or a comma we might want to get out of the loop early to make sure we don't miss it
                        if(input[i1] != '\0' && (input[i1 + 1] == ')' || input[i1 + 1] == ',' || input[i1 + 1] == '\0') && parenth_level1 == parenth_level + 1 && (!long_comment1 || (long_comment1 && i1 > 0 && checkstr(input, "*/", i1 - 1, false, nullptr))) && !line_comment1 && !string1 && !character1)
                        {
                            #if PRINT_MORE_DETAILS_PLEASE
                                println("Found string nothing was after it (success) at index ",i1," (line:",get_line(input, i1)," char:",get_char(input, i1),")");
                                display_info(input, i1);
                            #endif

                            //get out of the loop (we found the string)
                            found_string = true;
                            success = true;
                            break;

                        //if we didn't find a space when there is supposed to be one (when we aren't in some kind weired comment)
                        }else if(input[i1] != ' ' && input[i1] != '\t' && input[i1] != '\n' && input[i1] != '\\' && !long_comment1 && !line_comment1)
                        {
                            #if PRINT_MORE_DETAILS_PLEASE
                                println("Found string but there was something else other than string (failed), ' ' or '\\n' or '\\' at index ",i1," (line:",get_line(input, i1)," char:",get_char(input, i1),")");
                                display_info(input, i1);
                            #endif

                            //get out of the loop but failed so set success to false
                            found_string = false;
                            success = false;
                            break;
                        }

                        i1++;
                    }
                }
                
                //get out of the first loop (we are done searching for a string even if we found it or not)
                break;
            }

            i1++;
        }

    }

    #endif
    //}

    return {found_string, start_of_string, end_of_string};
}

uint64_t total_time_taken_by_update_parser = 0;
uint64_t longest_time_taken_by_update_parser = 0;
const char* longest_time_for_update_parser_region = "none";
long long n_of_string_searches = 0;
void update_parser(const char* input        ,
                   int&        i            ,
                   int&        parenth_level,
                   int&        bracket_level,
                   int&        brace_level  ,
                   uint8_t&    long_comment ,
                   uint8_t&    line_comment ,
                   uint8_t&    string       ,
                   uint8_t&    character    ,
                   uint8_t&    found_print  ,
                   uint8_t&    found_println)
{
    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGIN_PARSER_SLOWNESS
        tus();
    #endif

    #if PRINT_ALL_VARIABLES
        println("############################################################################################");
        display_info(input, i);
        println("(int)(i) = ",i," (",get_line(input, i),":",get_char(input, i),")");
        DEBUG((int)(parenth_level),
              (int)(bracket_level),
              (int)(brace_level  ),
              (int)(long_comment ),
              (int)(line_comment ),
              (int)(string       ),
              (int)(character    ),
              (int)(found_print  ),
              (int)(found_println));
    #endif

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "printing debug variables";
        }

        total_time_taken_by_update_parser += time;
    
        tus();
    }
    #endif

    if(i >= strlen(input))
    {
        println("UHHH so we have a big problem");
        delay(1000);
    };

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "checking for errors";
        }

        total_time_taken_by_update_parser += time;
        tus();
    }
    #endif

    //check for comments and enable either long_comment or line_comment depending on the situation {
    #if true

        //if we found the begining of a line comment
        if(checkstr(input, "//", i, false, nullptr) && !long_comment && !line_comment && !string && !character)
        {
            //enable line comment to shout to everything else that we are currently in a comment
            line_comment = 1;

        //check if we are getting out of a line comment
        }else if(checkstr(input, "\n", i, false, "\\", true) && !long_comment && line_comment && !string && !character)
        {
            //disable line comment to shout to everything else that we are no longer in a comment
            line_comment = 0;
        }

        //if we found the begining of a long comment
        if(checkstr(input, "/*", i, false, nullptr) && !long_comment && !line_comment && !string && !character)
        {
            //enabe long comment to shout to everything else that we are in a comment
            long_comment = 1;

        //check if we are getting out of a long comment
        }else if(i - 2 >= 0 && checkstr(input, "*/", i - 2, false, nullptr) && long_comment && !line_comment && !string && !character)
        {
            //disable long comment to shout to everything else that we are no longer in a comment
            long_comment = 0;
        }

    #endif
    //}

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "handling comments";
        }

        total_time_taken_by_update_parser += time;
        tus();
    }
    #endif

    //check for strings and characters and enable either string or character depending on the situation {
    #if true

        //if we found the begining of a string
        if(checkstr(input, "\"", i, false, nullptr) && !long_comment && !line_comment && !string && !character)
        {
            //enable string to shout to everything else that we are currently in a string
            string = 1;
        
        //if we found the end of the string
        }else if(checkstr(input, "\"", i, false, nullptr) && !long_comment && !line_comment && string && !character)
        {
            //do additional checks such as verifying the number of backslash character is an even amount
            int n_of_backslash = 0;
            {
                int j = i - 1;
                while(input[j] == '\\')
                {
                    n_of_backslash += 1;
                    j--;
                }
            }
        
            //if the number of backslash is even
            if(n_of_backslash % 2 == 0)
            {
                //disable string to shout to everything else that we are now out of the string
                string = 0;
            }
        }

        //if we found the begining of a character
        if(checkstr(input, "\'", i, false, nullptr) && !long_comment && !line_comment && !string && !character)
        {
            //enable character to shout to everything else that we are currently in a character
            character = 1;
        
        //if we found the end of the character
        }else if(checkstr(input, "\'", i, false, nullptr) && !long_comment && !line_comment && !string && character)
        {
            //do additional checks such as verifying the number of backslash character is an even amount
            int n_of_backslash = 0;
            {
                int j = i - 1;
                while(input[j] == '\\')
                {
                    n_of_backslash += 1;
                    j--;
                }
            }
        
            //if the number of backslash is even
            if(n_of_backslash % 2 == 0)
            {
                //disable character to shout to everything else that we are now out of the character
                character = 0;
            }
        }

    #endif
    //}

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "handling strings and characters";
        }

        total_time_taken_by_update_parser += time;
        tus();
    }
    #endif

    //check to update parenthesis / bracket / level depending on the situation {
    #if true

        //if we are not in a commment or some sort of string
        if(!long_comment && !line_comment && !string && !character)
        {
            //update parenthesis/brace/bracket levels all in one go
            if(checkstr(input, "(", i, false, nullptr))
            {
                parenth_level++;
            }else if(checkstr(input, ")", i, false, nullptr))
            {
                parenth_level--;
            }else if(checkstr(input, "{", i, false, nullptr))
            {
                brace_level++;
            }else if(checkstr(input, "}", i, false, nullptr))
            {
                brace_level--;
            }else if(checkstr(input, "[", i, false, nullptr))
            {
                bracket_level++;
            }else if(checkstr(input, "]", i, false, nullptr))
            {
                bracket_level--;
            }
        }

    #endif
    //}

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "handling parenthesis / bracket / brace levels";
        }

        total_time_taken_by_update_parser += time;
        tus();
    }
    #endif
    
    //check for println function calls and enable found_println to communicate this discovery all while ignoring comments and strings {
    #if true

        // if we found the print keyword
        if(checkstr(input, "print", i, false, " \t\n\r\f(<;,)}]:*&+-/%=!>^|?.\\", false, " \t\n\r({[,:*&!+-~=?;#\\/>)", false) && !long_comment && !line_comment && !string && !character)
        {
            //enable found print variable to shout to everything else that we found a print like keyword
            found_print = 1;

        // if we found the println keyword
        }else if(checkstr(input, "println", i, false, " \t\n\r\f(<;,)}]:*&+-/%=!>^|?.\\", false, " \t\n\r({[,:*&!+-~=?;#\\/>)", false) && !long_comment && !line_comment && !string && !character)
        {
            //enable found println variable to shout to everything else that we found a println like keyword
            found_println = 1;
        }

    #endif
    //}

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "println keyword detection";
        }

        total_time_taken_by_update_parser += time;
        tus();
    }
    #endif

    
    //test stuff to see where it finds that magic println keyword {
    #if true

        // if we just found a println like keyword
        if(found_print || found_println)
        {
            n_of_string_searches++;

            #if PRINT_ANYTHING
                println("================[DEBUGGING]================");
                println("found println at index ",i," (line:",get_line(input, i)," char:",get_char(input, i),")");
                
                display_info(input, i);
            #endif
            
            #if EXTRA_NEW_LINES
                //new lines 
                for(int k = 0; k < 9; k++){println();}
            #endif

            //find the next parenthesis by running the update_parser itself {
            #if true
            {//scoped so we forget about the variables we are about to create
        
                //skip the print / println keyword
                int        i1             = i            ;
                if(found_print)
                {
                    #if PRINT_ERRORS_PLEASE
                        //little error check if something unexpected happens
                        if(found_println)
                        {
                            println("ERROR line ",__LINE__,", notice, this is strange... uhhh so how the fuck did you manage to have both found_println and found_print keyword true???");
                        }
                    #endif
                    
                    i1 += 5;
                }else if(found_println)
                {
                    i1 += 7;
                }



                //we use this parser function itself to figure out where the next parenthesis is as we want to skip all comments and stuff like that
                int        parenth_level1 = parenth_level;
                int        bracket_level1 = bracket_level;
                int        brace_level1   = brace_level  ;
                uint8_t    long_comment1  = long_comment ;
                uint8_t    line_comment1  = line_comment ;
                uint8_t    string1        = string       ;
                uint8_t    character1     = character    ;
                uint8_t    found_print1   = 0            ;
                uint8_t    found_println1 = 0            ;

                //success variable to know if finding the whole parenthesis thing was successfull
                bool success = true;

                //go through the string using the update_parser command and checking if the parenthesis level increased or if we found something that isn't a comment like so : "println   I am not a comment <-- like this    ()"
                while(input[i1] != '\0')
                {
                    //update the parser, let it work its magic
                    update_parser(input         ,
                                  i1            ,
                                  parenth_level1,
                                  bracket_level1,
                                  brace_level1  ,
                                  long_comment1 ,
                                  line_comment1 ,
                                  string1       ,
                                  character1    ,
                                  found_print1  ,
                                  found_println1);

                    //if we found a parenthesis (parenthesis level increased compared to before)
                    if(parenth_level1 - parenth_level >= 1)
                    {
                        //operator successful get out of the loop
                        success = true;
                        break;
                    }

                    //if we didn't find a space when there is supposed to be one (when we aren't in some kind weired comment)
                    if(input[i1] != ' ' && input[i1] != '\t' && input[i1] != '\n' && input[i1] != '\\' && !long_comment1 && !line_comment1)
                    {
                        #if PRINT_ERRORS_PLEASE
                            //print error message (this isn't supposed to happen) and leave the while loop
                            println("ERROR (failed), found something other than space at (",get_line(input, i1),":",get_char(input, i1),")");

                            //display sum nice info
                            display_info(input, i1);
                        #endif

                        success = false;
                        break;

                    //if we found another println keyword or if any level decreased below 0
                    }else if(parenth_level1 - parenth_level < 0 || brace_level1 - brace_level < 0 || bracket_level1 - bracket_level < 0)
                    {
                        #if PRINT_ERRORS_PLEASE
                            //print error message (this isn't supposed to happen) and leave the while loop
                            println("ERROR (failed), parenth/brace/bracket level decreased below threshold 0 at (",get_line(input, i1),":",get_char(input, i1),")");

                            //display sum nice info
                            display_info(input, i1);
                        #endif

                        success = false;
                        break;

                    //if we found another print/println keyword then we surely missed the parenthesis because there was none
                    }else if(found_println1)
                    {
                        #if PRINT_ERRORS_PLEASE
                            //print error message (this isn't supposed to happen) and leave the while loop
                            println("ERROR (failed), didn't find any parenthesis after print/println keyword (",get_line(input, i1),":",get_char(input, i1),")");
                            
                            //display sum nice info
                            display_info(input, i1);
                        #endif

                        success = false;
                        break;
                    }
                    i1++;
                }

                //if we found a parenthesis
                if(success)
                {
                    #if PRINT_MORE_DETAILS_PLEASE
                        println("found parenthesis at index ",i1," (line:",get_line(input, i1)," char:",get_char(input, i1),"), now at parenth_level ",parenth_level1);                
                        display_info(input, i1);
                    #endif

                    //find the arguments of said print/println keyword{
                    #if true

                        //scope out (search for string)
                        {
                            FoundString f = search_for_string(input          ,
                                                              i1             ,
                                                              parenth_level  ,
                                                              bracket_level  ,
                                                              brace_level    ,
                                                              parenth_level1 ,
                                                              bracket_level1 ,
                                                              brace_level1   ,
                                                              long_comment1  ,
                                                              line_comment1  ,
                                                              string1        ,
                                                              character1     ,
                                                              found_print1   ,
                                                              found_println1 );

                            //if those details are already included (by print more details)
                            #if !PRINT_MORE_DETAILS_PLEASE
                                //if we found a string then we print info about it
                                if(f.found_string)
                                {
                                    #if PRINT_ANYTHING
                                        println("=============[FINDING STRINGS]=============");
                                        // println("string start");
                                        display_info(input, f.start_of_string);
                                        // println("string end");
                                        display_info(input, f.end_of_string);
                                    #endif
                                    
                                    //increase number of string counter
                                    n_of_strings++;
                                    
                                    //add the position to the array if it is in bounds of course
                                    if(string_index < sizeofarray(string_pos))
                                    {
                                        string_pos[string_index] = {f.start_of_string, f.end_of_string};
                                        string_index++;
                                    }
                                    
                                    #if EXTRA_NEW_LINES
                                        for(int k = 0; k < 6; k++){println();}
                                    #endif
                                }
                            #endif
                        }

                        i1++; //increase index (we don't want to double count the string double quotes) (search_for_string always leaves you at least one index behind the next comma)

                        #if PRINT_MORE_DETAILS_PLEASE
                            println("left search_for_string with index of ",i1," (",get_line(input, i1),":",get_char(input, i1),")");
                            display_info(input, i1);
                            println("trying to find comma");
                        #endif

                        bool found_comma = true;

                        //go through each index and find any commas until we see the end of the parenthesis
                        while(found_comma)
                        {
                            found_comma = false;

                            //go through the arguments until we either find a comma or the end of the parenthesis
                            while(input[i1] != '\0')
                            {                          

                                //update the parser, let it work its magic
                                update_parser(input         ,
                                              i1            ,
                                              parenth_level1,
                                              bracket_level1,
                                              brace_level1  ,
                                              long_comment1 ,
                                              line_comment1 ,
                                              string1       ,
                                              character1    ,
                                              found_print1  ,
                                              found_println1);
                                              
                                //get out of the loop if we got out of the print/println parenthesis
                                if(parenth_level1 <= parenth_level)
                                {
                                    found_comma = false;
                                    break;
                                }

                                //if we find a comma at the lower parenthesis level 
                                if(input[i1] == ',' && parenth_level1 == (parenth_level + 1) && !long_comment1 && !line_comment1 && !string1 && !character1)
                                {
                                    found_comma = true;
                                    break;
                                }

                                //increase the index
                                i1++;
                            }

                            if(input[i1] == '\0')
                            {   
                                #if PRINT_ERRORS_PLEASE
                                    println("ERROR, missing parenthesis for println keyword at index ",i," (",get_line(input, i),":",get_char(input, i),")");
                                    display_info(input, i);
                                #endif
                            }

                            //if we found a comma
                            if(found_comma)
                            {
                                #if PRINT_MORE_DETAILS_PLEASE
                                    println("found comma at index ",i1,"(",get_line(input, i1),":",get_char(input, i1),")");
                                    display_info(input, i1);
                                #endif

                                //scope out (search for string)
                                {
                                    FoundString f = search_for_string(input          ,
                                                                      i1             ,
                                                                      parenth_level  ,
                                                                      bracket_level  ,
                                                                      brace_level    ,
                                                                      parenth_level1 ,
                                                                      bracket_level1 ,
                                                                      brace_level1   ,
                                                                      long_comment1  ,
                                                                      line_comment1  ,
                                                                      string1        ,
                                                                      character1     ,
                                                                      found_print1   ,
                                                                      found_println1 );

                                    //if those details are already included (by print more details)
                                    #if !PRINT_MORE_DETAILS_PLEASE
                                        //if we found a string then we print info about it
                                        if(f.found_string)
                                        {
                                            #if PRINT_ANYTHING
                                                println("=============[FINDING STRINGS]=============");
        
                                                // println("string start");
                                                display_info(input, f.start_of_string);
                                                // println("string end");
                                                display_info(input, f.end_of_string);
                                            #endif
                                            
                                            //increase number of string counter
                                            n_of_strings++;
                                            
                                            //add the position to the array if it is in bounds of course
                                            if(string_index < sizeofarray(string_pos))
                                            {
                                                string_pos[string_index] = {f.start_of_string, f.end_of_string};
                                                string_index++;
                                            }

                                            #if EXTRA_NEW_LINES
                                                for(int k = 0; k < 6; k++){println();}
                                            #endif
                                        }
                                    #endif
                                }

                                //increase index (search_for_string always leaves you at least one index behind the next comma)
                                i1++;

                                #if PRINT_MORE_DETAILS_PLEASE
                                    println("left search_for_string with index of ",i1," (",get_line(input, i1),":",get_char(input, i1),")");
                                    display_info(input, i1);
                                #endif
                            }

                            //display some info as to how it ended
                            if(!found_comma)
                            {
                                #if PRINT_MORE_DETAILS_PLEASE
                                    println("search ended at index ",i1," (",get_line(input, i1),":",get_char(input, i),")");
                                    display_info(input, i1);
                                #endif
                            }
                        }
                    #endif
                    //}
                }

                #if PRINT_ANYTHING
                    //skip the println (since we just evaluated it)
                    println("skipped the println keyword up to ",i1 + 1," (",get_line(input, i1 + 1),":",get_char(input, i1 + 1),")");
                    display_info(input, i1 + 1);
                #endif

                i = i1 + 1;
            }
            #endif
            //}

            //disable found_println since we just did something with it
            found_print   = 0;
            found_println = 0;
        }

    #endif
    //}

    //DEBUGGING THE REASON FOR PARSER SLOWNESS
    #if DEBUGGING_PARSER_SLOWNESS
    {
        //test stuff to measure the time taken by update_parser
        uint64_t time = tue();

        if(time > longest_time_taken_by_update_parser)
        {
            longest_time_taken_by_update_parser = time;
            longest_time_for_update_parser_region = "string detection inside of println keyword parenthesis";
        }

        total_time_taken_by_update_parser += time;
    }
    #endif
}

int main(int argc, const char* argv[])
{
       

    //check for a wrong
    if(argc != 2)
    {
        #if PRINT_ERRORS_PLEASE
            println("ERROR 1- or 3+ arguments inputed in main of ",__FILE__," this file requires 2 argument, you inputed ",argc);
        #endif
        return 1;
    }

    #if PRINT_PARSED_FILE_PLEASE
        println("running parser on ",argv[1]);
    #endif

    
    //copy string that is inside of file path
    std::string fileString = readfile(argv[1]);

    input = fileString.c_str();


    //clear string_pos array
    clearArray(string_pos, {0, 0});

    //go through the whole input string
    i = 0;
    while(input[i] != '\0')
    {
        //update the parser, let it work its magic
        update_parser(input        ,
                      i            ,
                      parenth_level,
                      bracket_level,
                      brace_level  ,
                      long_comment ,
                      line_comment ,
                      string       ,
                      character    ,
                      found_print  ,
                      found_println);

        // if(get_line(input, i) >= 34)
        // {
            // println("############################################################################################");
            // display_info(input, i);
            // DEBUG((int)(i            ),
            //       (int)(parenth_level),
            //       (int)(bracket_level),
            //       (int)(brace_level  ),
            //       (int)(long_comment ),
            //       (int)(line_comment ),
            //       (int)(string       ),
            //       (int)(character    ),
            //       (int)(found_print  ),
            //       (int)(found_println));
        // }

        //increase the index every iteration
        i++;
    }

    #if PRINT_ANYTHING
        //print a nice end of code to indicate that the code is done running
        println("===============[END OF CODE]===============");
        println("there was ",n_of_strings," strings");
    #endif

    memcpy(output, input, strlen(input) + 1);  // Copies \0 too!

    //modify output to have the F() macro around all strings found
    for(int k = (string_index - 1); k >= 0; k--)
    {
        DoubleIndex pos = string_pos[k];
        
        //displace once again this time for the ")" end of the F() macro
        push(output, pos.ie + 1, 1);

        //set that index to ")" end of the F() macro
        output[pos.ie + 1] = ')';
    
        //displace the output where we want to set a character
        push(output, pos.is, 2);

        //set the index to "F(" start of the F() macro
        output[pos.is + 0] = 'F';
        output[pos.is + 1] = '(';
    }

    
    #if PRINT_ANYTHING
        // for(int k = 0; k < 100; k++)
        // {
        //     println();
        // }
        println();
        println("output is the following ```cpp");
        println(output);
        println("```");
    #endif

    setfile(argv[1], output);
}


#endif
