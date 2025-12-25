
#include <vxWorks.h>
#include <version.h>

#if (_WRS_VXWORKS_MAJOR > 6) || ((_WRS_VXWORKS_MAJOR == 6) && (_WRS_VXWORKS_MINOR >= 9))
#  include "cpptest/impl/thread/vxworks_kword.inc"
#elif defined(_WRS_KERNEL) || !defined(_WRS_VXWORKS_MAJOR) || _WRS_VXWORKS_MAJOR < 6
#  include "cpptest/impl/thread/vxworks_kernel.inc"
#elif (_WRS_VXWORKS_MAJOR == 6) && (_WRS_VXWORKS_MINOR >= 6)
#  include "cpptest/impl/thread/vxworks_smp.inc"
#else
#  include "cpptest/impl/thread/vxworks_rtp.inc"
#endif
