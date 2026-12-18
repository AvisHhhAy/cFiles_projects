#ifndef __STATUS_H__
#define __STATUS_H__



/** Includes ****************************/


/** Macros ******************************/


/** typedef *****************************/
typedef enum STATUS_e {
	ERROR_UNINITIALIZED = -200,
	ERROR_FILE_NOT_FOUND,
	ERROR_MEMORY_ALLOCATION_FAILED,
	ERROR_INVALID_INPUT,
	ERROR_WRONG_NUMBER_OF_PARAMETERS,
	ERROR_NULL_POINTER_EXCEPTION,
	ERROR_INVALID_PARAMETERS,
	ERROR_INTERNAL_ERROR,
	ERROR_BUFFER_OVERFLOW,
	STATUS_SUCCESS = 0,
	STATUS_FAILED = 1,
}STATUS_e;

/** Enum ********************************/


/** Structs *****************************/


/** Global variables ********************/


/** Functions ***************************/

#endif
