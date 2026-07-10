#ifndef TYPES_H
#define TYPES_H


// Define unsigned int as uint
typedef unsigned int uint;

// Status values used to indicate success or failure
typedef enum
{
    m_success,
    m_failure
} Status;

// Operation types supported by the MP3 Tag Reader and Editor
typedef enum
{
    m_view,
    m_edit,
    m_unsupported
} OperationType;

#endif