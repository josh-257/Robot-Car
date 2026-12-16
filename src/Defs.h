#ifndef DEFS_H
#define DEFS_H

#define DIMENSION_OF(a) (sizeof(a)/sizeof(a[0]))

typedef enum {
    PARSER_DATA_FRAME_READY,
    PARSER_IN_PROGRESS, 
    PARSER_CHECKSUM_ERROR
}Parser_Return_Status_t;

typedef enum _Parser_State_t{
    PARSER_LOOKING_FOR_START = 0,
    PARSER_LOOKING_FOR_DATA_TYPE,
    PARSER_LOOKING_FOR_DATA,
    PARSER_LOOKING_FOR_CHECKSUM
}Parser_State_t;

typedef enum {
    STATUS_OK,
    STATUS_NO_DATA,
    STATUS_INVALID_DATA,
    STATUS_FAIL
}Return_Status_t;

#endif