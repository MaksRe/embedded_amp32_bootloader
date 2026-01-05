
#ifndef _STRINGIFICATION_H_
#define _STRINGIFICATION_H_

    #define STRINGIFY(x) #x
    #define TOSTRING(x) STRINGIFY(x)

    #define DO_PRAGMA(x) _Pragma (#x)

    #define TODO(x) DO_PRAGMA(message ("***************************** TODO: " TOSTRING(__FILE__) " (" TOSTRING(__LINE__) ")\n"\
                                       "                                    " #x ))
    #define INFO(x) DO_PRAGMA(message ("***************************** INFO: " TOSTRING(__FILE__) " (" TOSTRING(__LINE__) ")\n"\
                                       "                                    " #x ))
    #define WARNING(x) DO_PRAGMA(message ("***************************** WARNING: " TOSTRING(__FILE__) " (" TOSTRING(__LINE__) ")\n"\
                                       "                                    " #x ))

    #define PRE_PRINT(x) DO_PRAGMA(message ("----------------------------- " #x))
    #define PRE_PRINT_VAL(x, val) DO_PRAGMA(message ("----------------------------- " #x " = " TOSTRING(val)))

#endif
