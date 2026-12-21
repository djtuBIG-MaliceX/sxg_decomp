// sub_22518 @ 0x22518 size 0x47c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_22518(int a1, int a2)
{
  int v2; // ecx
  int v5; // edi
  int v6; // edx
  int v25; // eax
  int v26; // edx
  __int16 result; // ax
  int v31; // [esp+10h] [ebp-1Ch]
  int v35; // [esp+20h] [ebp-Ch]

  v2 = a2;
  if ( a2 != 0 )
  {
    _EBX = (_DWORD *)(a1 + 24576);
    _ESI = dword_CBBA0;
    LOWORD(v5) = dword_CC85C;
    do
    {
      __asm
      {
        fld     dword ptr [ebx+4]
        fld     dword ptr [ebx]
      }
      v6 = dword_CC050;
      *_EBX = dword_CC04C;
      _EBX[1] = v6;
      __asm
      {
        fld     flt_CBDB4
        fmul    st, st(1)
        fld     flt_CBDB0
        fmul    flt_CC00C
        fld     flt_CBDB8
        fmul    flt_CC010
        fxch    st(3)
        fstp    flt_CC00C
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CBE58
        fmul    st, st(1)
        fld     flt_CBE54
        fmul    flt_CC010
        fld     flt_CBE5C
        fmul    flt_CC014
        fxch    st(3)
        fstp    flt_CC010
        faddp   st(1), st
        faddp   st(1), st
        fxch    st(1)
        fld     flt_CBE1C
        fmul    st, st(1)
        fld     flt_CBE18
        fmul    flt_CC000
        fld     flt_CBE20
        fmul    flt_CC004
        fxch    st(3)
        fstp    flt_CC000
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CBE28
        fmul    st, st(1)
        fld     flt_CBE24
        fmul    flt_CC004
        fld     flt_CBE2C
        fmul    flt_CC008
        fxch    st(3)
        fstp    flt_CC004
        faddp   st(1), st
        faddp   st(1), st
      }
      __asm
      {
        fstp    flt_CC008
        fstp    flt_CC014
      }
      if ( (v2 & 3) == 0 )
      {
        __asm
        {
          fld     flt_CC048
          fadd    flt_CBD94
          fld     flt_CC054
          fadd    flt_CBEB4
          fcom    ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
          __asm { fsub    ds:flt_4CFFC }
        __asm
        {
          fstp    flt_CC054
          fcom    ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
          __asm { fsub    ds:flt_4CFFC }
        __asm
        {
          fst     flt_CC048
          fsub    flt_CBD70
          fabs
          fcom    ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4CFFC
            fchs
          }
        }
        __asm
        {
          fsub    flt_CBD74
          fst     st(1)
          fabs
          fcomp   ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fcomp   ds:flt_4CFF4
            fnstsw  ax
            fld     ds:flt_4CFF8
          }
          if ( (_AX & 0x100) != 0 )
            __asm { fchs }
        }
        __asm
        {
          fmul    flt_CBD80
          fld     flt_CC01C
          fmul    flt_CBD7C
          faddp   st(1), st
          fst     flt_CC01C
          fsub    flt_CBD84
          fmul    ds:flt_4D000
          fst     st(1)
          fabs
          fcomp   ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fcomp   ds:flt_4CFF4
            fnstsw  ax
            fld     ds:flt_4CFF8
          }
          if ( (_AX & 0x100) != 0 )
            __asm { fchs }
        }
        __asm
        {
          fld     flt_CBDC4
          fmul    st, st(1)
          fadd    ds:flt_4CFF8
          fstp    [ebp+var_4]
          fmul    flt_CBD8C
          fld     flt_CC054
          fsub    flt_CBD88
          fabs
          fcom    ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4CFFC
            fchs
          }
        }
        __asm
        {
          fmul    flt_CBD90
          faddp   st(1), st
          fist    [ebp+var_1C]
          fisub   [ebp+var_1C]
          fld     ds:flt_4CFF8
          fsub    st, st(1)
          fstp    [ebp+var_14]
          fstp    [ebp+var_18]
          fld     flt_CC048
          fsub    flt_CBD9C
          fabs
          fcom    ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4CFFC
            fchs
          }
        }
        __asm
        {
          fsub    flt_CBDA0
          fst     st(1)
          fabs
          fcomp   ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fcomp   ds:flt_4CFF4
            fnstsw  ax
            fld     ds:flt_4CFF8
          }
          if ( (_AX & 0x100) != 0 )
            __asm { fchs }
        }
        __asm
        {
          fmul    flt_CBDA8
          fld     flt_CC028
          fmul    flt_CBDA4
          faddp   st(1), st
          fst     flt_CC028
          fsub    flt_CBDAC
          fmul    ds:flt_4D000
          fst     st(1)
          fabs
          fcomp   ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fcomp   ds:flt_4CFF4
            fnstsw  ax
            fld     ds:flt_4CFF8
          }
          if ( (_AX & 0x100) != 0 )
            __asm { fchs }
        }
        __asm
        {
          fld     flt_CBE08
          fmul    st, st(1)
          fadd    ds:flt_4CFF8
          fstp    [ebp+var_10]
          fmul    flt_CBDCC
          fld     flt_CC054
          fsub    flt_CBDC8
          fabs
          fcom    ds:flt_4CFF8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4CFFC
            fchs
          }
        }
        __asm
        {
          fmul    flt_CBDD0
          faddp   st(1), st
          fist    [ebp+var_C]
          fisub   [ebp+var_C]
          fld     ds:flt_4CFF8
          fsub    st, st(1)
          fstp    [ebp+var_8]
          fstp    [ebp+var_20]
        }
      }
      _EAX = ((_WORD)v5 + (_WORD)v31 + (_WORD)dword_CBF58) & 0x7FFF;
      _EDX = ((_WORD)v5 + (_WORD)v31 + (_WORD)dword_CBF5C) & 0x7FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_14]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_18]
        faddp   st(1), st
        fmul    [ebp+var_4]
        fmul    flt_CBE88
      }
      _EAX = ((_WORD)v5 + (_WORD)v35 + (_WORD)dword_CBF6C) & 0x7FFF;
      _EDX = ((_WORD)v5 + (_WORD)v35 + (_WORD)dword_CBF70) & 0x7FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_8]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_20]
        faddp   st(1), st
        fmul    [ebp+var_10]
        fmul    flt_CBE9C
        fld     flt_CC014
        fmul    flt_CBE80
        fld     flt_CC008
        fmul    flt_CBE98
        faddp   st(2), st
        faddp   st(2), st
        fmul    flt_CC058
        fstp    dword_CC050
        fmul    flt_CC058
        fstp    dword_CC04C
      }
      v25 = ((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF;
      v26 = ((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF;
      __asm
      {
        fld     flt_CC014
        fld     flt_CC008
        fld     flt_CBE6C
        fld     flt_CBE60
        fmul    st, st(2)
        faddp   st(3), st
        fmulp   st(1), st
        fstp    dword ptr [esi+edx*4]
      }
      *(float *)(_ESI + 4 * v26) = _ET1;
      __asm { fstp    dword ptr [esi+eax*4] }
      *(float *)(_ESI + 4 * v25) = _ET1;
      __asm
      {
        fld     flt_CC058
        fmul    flt_CBEAC
        fadd    flt_CBEA8
        fst     flt_CC058
        fcomp   ds:flt_4CFF8
        fnstsw  ax
      }
      if ( (result & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      _EBX += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC85C = v5;
  }
  return result;
}

