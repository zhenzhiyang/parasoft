
#include CPPTEST_stdio
#include CPPTEST_stdlib
#include CPPTEST_string

/* Include target-dependent implementation */
#if defined(__TASKING__)
  #include "cpptest/impl/transport/lauterbach_fdx/tricore/t32fdx.inc"
#elif defined(__ppc__) || defined(__ppc)
  #include "cpptest/impl/transport/lauterbach_fdx/ppc/t32fdx.inc"
#elif defined(__arm)
  #include "cpptest/impl/transport/lauterbach_fdx/arm/t32fdx.inc"
#else
  #error "No FDX target implementation selected"
#endif

#define FDX_BUFFER_SIZE 1024
T32_Fdx_DefineChannel(TestsSendChannel,FDX_BUFFER_SIZE);

/****************************************************************************
 *
 * Initialization
 *
 ****************************************************************************/

static int cpptestInitializeStream(void)
{
    T32_Fdx_InitChannel(TestsSendChannel);
    T32_Fdx_EnableChannel(TestsSendChannel);
    return 1;
}

/****************************************************************************
 *
 * Finalization
 *
 ****************************************************************************/

static void cpptestFinalizeStream(void)
{
}

/****************************************************************************
 *
 * Sending data
 *
 ****************************************************************************/

static int cpptestSendData(const char* data, unsigned size)
{
    return T32_Fdx_Send(&TestsSendChannel, (void *)data, size) != size;
}

/****************************************************************************
 *
 * Flushing data
 *
 ****************************************************************************/

static int cpptestFlushData(void)
{
    while (T32_Fdx_Pending(&TestsSendChannel)) {
        T32_Fdx_Poll();
    }
    return 1;
}
