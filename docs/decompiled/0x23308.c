// sub_23308 @ 0x23308 size 0x373
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_23308(int a1, int a2)
{
  int v2; // ecx
  int v5; // edi
  int v6; // edx
  int v14; // eax
  int v15; // edx
  __int16 result; // ax
  int v25; // [esp+14h] [ebp-1Ch]
  int v29; // [esp+24h] [ebp-Ch]
  int v30; // [esp+28h] [ebp-8h]

  v2 = a2;
  if ( a2 != 0 )
  {
    _EBX = (_DWORD *)(a1 + 24576);
    _ESI = dword_CBBA0;
    LOWORD(v5) = dword_CC868;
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
          fcom    ds:flt_4D028
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
          __asm { fsub    ds:flt_4D02C }
        __asm
        {
          fst     flt_CC048
          fabs
          fmul    flt_CBD8C
          fist    [ebp+var_1C]
          fisub   [ebp+var_1C]
          fld     ds:flt_4D028
          fsub    st, st(1)
          fld     flt_CC048
          fsub    flt_CBD9C
          fabs
          fcom    ds:flt_4D028
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4D02C
            fchs
          }
        }
        __asm
        {
          fmul    flt_CBDCC
          fist    [ebp+var_C]
          fisub   [ebp+var_C]
          fld     ds:flt_4D028
          fsub    st, st(1)
          fld     flt_CC048
          fsub    flt_CBDD8
          fabs
          fcom    ds:flt_4D028
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4D02C
            fchs
          }
        }
        __asm
        {
          fmul    flt_CBE0C
          fist    [ebp+var_8]
          fisub   [ebp+var_8]
          fld     ds:flt_4D028
          fsub    st, st(1)
          fstp    [ebp+var_20]
          fstp    [ebp+var_24]
          fstp    [ebp+var_4]
          fstp    [ebp+var_18]
          fstp    [ebp+var_10]
          fstp    [ebp+var_14]
        }
      }
      _EAX = ((_WORD)v5 + (_WORD)v25 + (_WORD)dword_CBF58) & 0x7FFF;
      _EDX = ((_WORD)v5 + (_WORD)v25 + (_WORD)dword_CBF5C) & 0x7FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_10]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_14]
        faddp   st(1), st
        fst     st(1)
        fmul    flt_CBE88
        fld     flt_CC014
        fmul    flt_CBE80
        faddp   st(1), st
        fxch    st(1)
        fmul    flt_CBE64
      }
      _EAX = ((_WORD)v5 + (_WORD)v29 + (_WORD)dword_CBF6C) & 0x7FFF;
      _EDX = ((_WORD)v5 + (_WORD)v29 + (_WORD)dword_CBF70) & 0x7FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_4]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_18]
        faddp   st(1), st
        fst     st(3)
        fmul    flt_CBE9C
        fld     flt_CC008
        fmul    flt_CBE98
        faddp   st(1), st
        fxch    st(3)
        fmul    flt_CBE74
      }
      __asm
      {
        fadd    flt_CC008
        fxch    st(1)
        fadd    flt_CC014
        fld     flt_CC008
        fmul    flt_CBE60
      }
      __asm { faddp   st(1), st }
      v14 = ((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF;
      v15 = ((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF;
      __asm { fstp    dword ptr [esi+eax*4] }
      *(float *)(_ESI + 4 * v14) = _ET1;
      __asm { fstp    dword ptr [esi+edx*4] }
      *(float *)(_ESI + 4 * v15) = _ET1;
      _EAX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF84) & 0x7FFF;
      _EDX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF88) & 0x7FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_20]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_24]
        faddp   st(1), st
        fmul    flt_CBE8C
        faddp   st(3), st
      }
      _EAX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF98) & 0x7FFF;
      _EDX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF9C) & 0x7FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_20]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_24]
        faddp   st(1), st
        fmul    flt_CBEA4
        faddp   st(2), st
        fmul    flt_CC058
        fstp    dword_CC04C
        fmul    flt_CC058
        fstp    dword_CC050
        fld     flt_CC058
        fmul    flt_CBEAC
        fadd    flt_CBEA8
        fst     flt_CC058
        fcomp   ds:flt_4D028
        fnstsw  ax
      }
      if ( (result & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      _EBX += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC868 = v5;
  }
  return result;
}

