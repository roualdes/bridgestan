#ifndef BRIDGESTAN_TYPES_H
#define BRIDGESTAN_TYPES_H

#ifdef __cplusplus
#include <cstddef>  // for size_t
class bs_model;
class bs_rng;
class bs_error;

#else
#include <stddef.h>   // for size_t
#include <stdbool.h>  // for bool
typedef struct bs_model bs_model;  ///< Opaque type for model
typedef struct bs_rng bs_rng;      ///< Opaque type for RNG
typedef struct bs_error bs_error;  ///< Opaque type for errors
#endif

typedef enum {
  generic = 0,    ///< A generic runtime error from Stan.
  rejection = 1,  ///< A rejection during model evaluation. Non-fatal.
  config = 2,     ///< An invalid configuration was supplied.
} BridgeStanErrorType;

#endif
