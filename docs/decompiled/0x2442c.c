// sub_2442C @ 0x2442c size 0x36c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_2442C(int a1, int a2)
{
  int v2; // ecx
  int v4; // edi
  int v5; // eax
  __int16 result; // ax

  v2 = a2;
  if ( a2 != 0 )
  {
    _EBX = (int *)(a1 + 24576);
    LOWORD(v4) = dword_CE87C;
    do
    {
      __asm
      {
        fld     dword ptr [ebx]
        fmul    flt_CBD6C
        fld     dword ptr [ebx+4]
        fmul    flt_CBD70
        faddp   st(1), st
      }
      v5 = dword_CC04C;
      dword_CC04C = *_EBX;
      *_EBX = v5;
      _EAX = dword_CC050;
      dword_CC050 = _EBX[1];
      _EBX[1] = _EAX;
      __asm
      {
        fld     flt_CBD78
        fmul    st, st(1)
        fld     flt_CBD74
        fmul    flt_CC010
        fld     flt_CBD7C
        fmul    flt_CC014
        fxch    st(3)
        fstp    flt_CC010
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CBD84
        fmul    st, st(1)
        fld     flt_CBD80
        fmul    flt_CC014
        fld     flt_CBD88
        fmul    flt_CC018
        fxch    st(3)
        fstp    flt_CC014
        faddp   st(1), st
        faddp   st(1), st
        fst     flt_CC018
        fmul    flt_CBD90
        fst     st(1)
        fabs
        fcomp   ds:flt_4D05C
        fnstsw  ax
      }
      if ( (_EAX & 0x100) == 0 )
      {
        __asm
        {
          fcomp   ds:flt_4D054
          fnstsw  ax
          fld     ds:flt_4D05C
        }
        if ( (_AX & 0x100) != 0 )
          __asm { fchs }
      }
      __asm
      {
        fld     flt_CBDFC
        fmul    st, st(1)
        fxch    st(1)
        fmul    flt_CBDC4
        fst     st(2)
        fabs
        fcomp   ds:flt_4D05C
        fnstsw  ax
        fxch    st(1)
      }
      if ( (_AX & 0x100) == 0 )
      {
        __asm
        {
          fcomp   ds:flt_4D054
          fnstsw  ax
          fld     ds:flt_4D05C
        }
        if ( (_AX & 0x100) != 0 )
          __asm { fchs }
      }
      __asm
      {
        fld     flt_CBE00
        fmul    st, st(1)
        faddp   st(2), st
        fmul    flt_CBDD4
        fst     st(2)
        fabs
        fcomp   ds:flt_4D05C
        fnstsw  ax
        fxch    st(1)
      }
      if ( (_AX & 0x100) == 0 )
      {
        __asm
        {
          fcomp   ds:flt_4D054
          fnstsw  ax
          fld     ds:flt_4D05C
        }
        if ( (_AX & 0x100) != 0 )
          __asm { fchs }
      }
      __asm
      {
        fld     flt_CBE04
        fmul    st, st(1)
        faddp   st(2), st
        fmul    flt_CBDE0
        fst     st(2)
        fabs
        fcomp   ds:flt_4D05C
        fnstsw  ax
        fxch    st(1)
      }
      if ( (_AX & 0x100) == 0 )
      {
        __asm
        {
          fcomp   ds:flt_4D054
          fnstsw  ax
          fld     ds:flt_4D05C
        }
        if ( (_AX & 0x100) != 0 )
          __asm { fchs }
      }
      __asm
      {
        fld     flt_CBE08
        fmul    st, st(1)
        faddp   st(2), st
        fmul    flt_CBDEC
        fst     st(2)
        fabs
        fcomp   ds:flt_4D05C
        fnstsw  ax
        fxch    st(1)
      }
      if ( (_AX & 0x100) == 0 )
      {
        __asm
        {
          fcomp   ds:flt_4D054
          fnstsw  ax
          fld     ds:flt_4D05C
        }
        if ( (_AX & 0x100) != 0 )
          __asm { fchs }
      }
      __asm
      {
        fld     flt_CBE0C
        fmul    st, st(1)
        faddp   st(2), st
        fmul    flt_CBDF8
        fst     st(2)
        fabs
        fcomp   ds:flt_4D05C
        fnstsw  ax
        fxch    st(1)
      }
      if ( (_AX & 0x100) == 0 )
      {
        __asm
        {
          fcomp   ds:flt_4D054
          fnstsw  ax
          fld     ds:flt_4D05C
        }
        if ( (_AX & 0x100) != 0 )
          __asm { fchs }
      }
      __asm
      {
        fmul    flt_CBE10
        faddp   st(1), st
        fmul    flt_CBE3C
        fld     flt_CBE44
        fmul    st, st(1)
        fld     flt_CBE40
        fmul    flt_CC01C
        fld     flt_CBE48
        fmul    flt_CC020
        fxch    st(3)
        fstp    flt_CC01C
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CC020
        fld     flt_CC028
        fld     flt_CBE5C
        fmul    st, st(3)
        fld     flt_CBE58
        fmul    st, st(3)
        fld     flt_CBE50
        fmul    st, st(3)
        fld     flt_CBE54
        fmul    flt_CC024
        fld     flt_CBE4C
        fmul    flt_CC02C
        faddp   st(1), st
        faddp   st(1), st
        faddp   st(1), st
        faddp   st(1), st
        fxch    st(3)
        fstp    flt_CC020
        fstp    flt_CC02C
        fstp    flt_CC024
        fld     flt_CBE64
        fmul    st, st(1)
        fld     flt_CBE60
        fmul    flt_CC028
        fld     flt_CBE68
        fmul    flt_CC030
        fxch    st(3)
        fstp    flt_CC028
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CBE78
        fmul    st, st(1)
        fld     flt_CBE84
        fmul    st, st(2)
        fld     flt_CBE6C
        fmul    dword_CC04C
        fld     flt_CBE7C
        fmul    dword_CC050
        faddp   st(2), st
        faddp   st(2), st
        fmul    flt_CC058
        fstp    dword_CC050
        fmul    flt_CC058
        fstp    dword_CC04C
        fstp    flt_CC030
        fld     flt_CC058
        fmul    flt_CBEAC
        fadd    flt_CBEA8
        fst     flt_CC058
        fcomp   ds:flt_4D058
        fnstsw  ax
      }
      if ( (result & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      _EBX += 2;
      v4 = ((_WORD)v4 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CE87C = v4;
  }
  return result;
}

