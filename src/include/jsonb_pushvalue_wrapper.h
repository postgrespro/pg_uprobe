#include "postgres.h"
#include "utils/jsonb.h"

#if PG_VERSION_NUM >= 190000
static pg_always_inline JsonbValue *
PushJsonbValueWrapper(void **pstate, JsonbIteratorToken seq,
					  JsonbValue *jbval)
{
	JsonbInState **instate = (JsonbInState **) pstate;
	if (*instate == NULL)
		*instate = (JsonbInState *) palloc0(sizeof(JsonbInState));
	
	pushJsonbValue(*instate, seq, jbval);

	return (*instate)->result;
}

static pg_always_inline JsonbValue *
PStateGetContValue(void **pstate)
{
    JsonbInState **instate = (JsonbInState **) pstate;
    
    if (*pstate == NULL)
        return NULL;
    
    return &(*instate)->parseState->contVal;
}

#else
static pg_always_inline JsonbValue *
PushJsonbValueWrapper(void **pstate, JsonbIteratorToken seq,
					  JsonbValue *jbval)
{
	return pushJsonbValue((JsonbParseState **) pstate, seq, jbval);
}

static pg_always_inline JsonbValue *
PStateGetContValue(void **pstate)
{
    JsonbParseState **state = (JsonbParseState **) pstate;
    
    if (*state == NULL)
        return NULL;
    
    return &(*state)->contVal;
}

#endif