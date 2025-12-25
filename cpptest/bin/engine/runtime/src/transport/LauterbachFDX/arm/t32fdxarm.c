/**************************************************************************

	ARM DCC communication variant

	DEFINES:
		ARM7   : Use Communication Registers for ARM7
		ARM9   : Use Communication Registers for ARM9
		ARM11  : Use Communication Registers for ARM11
		XSCALE : Use Communication Registers for XSCALE

    (c) Lauterbach GmbH
	http://www.lauterbach.com/

**************************************************************************/
#if defined(CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION) && defined(CPPTEST_FDX_ARM)
#if defined(T32_FDX_DCC)||defined(T32_FDX_DCC3)


#if defined(ARM9)||defined(ARM7)

unsigned int T32_TsMon_SendStatus(void)
{
    int             status;

    __asm
    {
	MRC             p14, 0, status, c0, c0;
    }
    return (status & 2);
}


void T32_TsMon_SendWord(unsigned int data)
{
    __asm
    {
	MCR             p14, 0, data, c1, c0
    }
}


unsigned int T32_TsMon_ReceiveStatus(void)
{
    int             status;

    __asm
    {
	MRC             p14, 0, status, c0, c0;
    }

    return (status & 1);
}


unsigned int T32_TsMon_ReceiveWord(void)
{
    unsigned int    data;

    __asm
    {
	MRC             p14, 0, data, c1, c0;
    }

    return data;
}

#endif

#ifdef ARM11

unsigned int T32_TsMon_SendStatus(void)
{
    int             status;

    __asm
    {
	MRC             p14, 0, status, c0, c1;
    }
    return (status & 0x20000000);
}


void T32_TsMon_SendWord(unsigned int data)
{
    __asm
    {
	MCR             p14, 0, data, c0, c5
    }
}


unsigned int T32_TsMon_ReceiveStatus(void)
{
    int             status;

    __asm
    {
	MRC             p14, 0, status, c0, c1;
    }

    return (status & 0x40000000);
}


unsigned int T32_TsMon_ReceiveWord(void)
{
    unsigned int    data;

    __asm
    {
	MRC             p14, 0, data, c0, c5;
    }

    return data;
}

#endif

#ifdef XSCALE

unsigned int T32_TsMon_SendStatus(void)
{
    int             status;

    __asm
    {
	MRC             p14, 0, status, c14, c0, 0;
    }
    return (status & 0x10000000);
}


void T32_TsMon_SendWord(unsigned int data)
{
    __asm
    {
	MCR             p14, 0, data, c8, c0, 0
    }
}


unsigned int T32_TsMon_ReceiveStatus(void)
{
    int             status;

    __asm
    {
	MRC             p14, 0, status, c14, c0, 0;
    }

    return (status & 0x80000000);
}


unsigned int T32_TsMon_ReceiveWord(void)
{
    unsigned int    data;

    __asm
    {
	MRC             p14, 0, data, c9, c0, 0;
    }

    return data;
}

#endif

#endif
/**************************************************************************

	ARM timebase (enter code here)

**************************************************************************/

unsigned long T32_Fdx_GetTimebase()
{
    return 0;
}

#endif /*defined(CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION) && defined(CPPTEST_FDX_ARM)*/