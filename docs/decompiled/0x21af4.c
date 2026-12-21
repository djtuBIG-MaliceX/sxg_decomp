// sub_21AF4 @ 0x21af4 size 0x357
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_21AF4(int a1, int a2)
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
    _EBX = (_DWORD *)(a1 + 0x4000);
    _ESI = dword_CBB9C;
    LOWORD(v5) = dword_CC84C;
    do
    {
      __asm
      {
        fld     dword ptr [ebx+4]
        fld     dword ptr [ebx]
      }
      v6 = dword_CBFF0;
      *_EBX = dword_CBFEC;
      _EBX[1] = v6;
      __asm
      {
        fld     flt_CBCE0
        fmul    st, st(1)
        fld     flt_CBCDC
        fmul    flt_CBFE0
        fld     flt_CBCE4
        fmul    flt_CBFE4
        fxch    st(3)
        fstp    flt_CBFE0
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CBCEC
        fmul    st, st(1)
        fld     flt_CBCE8
        fmul    flt_CBFE4
        fld     flt_CBCF0
        fmul    flt_CBFE8
        fxch    st(3)
        fstp    flt_CBFE4
        faddp   st(1), st
        faddp   st(1), st
        fxch    st(1)
        fld     flt_CBCAC
        fmul    st, st(1)
        fld     flt_CBCA8
        fmul    flt_CBFF4
        fld     flt_CBCB0
        fmul    flt_CBFF8
        fxch    st(3)
        fstp    flt_CBFF4
        faddp   st(1), st
        faddp   st(1), st
        fld     flt_CBCB8
        fmul    st, st(1)
        fld     flt_CBCB4
        fmul    flt_CBFF8
        fld     flt_CBCBC
        fmul    flt_CBFFC
        fxch    st(3)
        fstp    flt_CBFF8
        faddp   st(1), st
        faddp   st(1), st
      }
      __asm
      {
        fstp    flt_CBFFC
        fstp    flt_CBFE8
      }
      if ( (v2 & 3) == 0 )
      {
        __asm
        {
          fld     flt_CBFDC
          fadd    flt_CBBDC
          fcom    ds:flt_4CFD8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
          __asm { fsub    ds:flt_4CFDC }
        __asm
        {
          fst     flt_CBFDC
          fabs
          fmul    flt_CBC20
          fist    [ebp+var_1C]
          fisub   [ebp+var_1C]
          fld     ds:flt_4CFD8
          fsub    st, st(1)
          fld     flt_CBFDC
          fsub    flt_CBC4C
          fabs
          fcom    ds:flt_4CFD8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4CFDC
            fchs
          }
        }
        __asm
        {
          fmul    flt_CBC58
          fist    [ebp+var_C]
          fisub   [ebp+var_C]
          fld     ds:flt_4CFD8
          fsub    st, st(1)
          fld     flt_CBFDC
          fsub    flt_CBC88
          fabs
          fcom    ds:flt_4CFD8
          fnstsw  ax
        }
        if ( (_AX & 0x100) == 0 )
        {
          __asm
          {
            fsub    ds:flt_4CFDC
            fchs
          }
        }
        __asm
        {
          fmul    flt_CBC94
          fist    [ebp+var_8]
          fisub   [ebp+var_8]
          fld     ds:flt_4CFD8
          fsub    st, st(1)
          fstp    [ebp+var_20]
          fstp    [ebp+var_24]
          fstp    [ebp+var_4]
          fstp    [ebp+var_18]
          fstp    [ebp+var_10]
          fstp    [ebp+var_14]
        }
      }
      _EAX = ((_WORD)v5 + (_WORD)v25 + (_WORD)dword_CBEDC) & 0x1FFF;
      _EDX = ((_WORD)v5 + (_WORD)v25 + (_WORD)dword_CBEE0) & 0x1FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_10]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_14]
        faddp   st(1), st
        fst     st(1)
        fmul    flt_CBD38
        fxch    st(1)
        fmul    flt_CBCF4
      }
      _EAX = ((_WORD)v5 + (_WORD)v29 + (_WORD)dword_CBEF0) & 0x1FFF;
      _EDX = ((_WORD)v5 + (_WORD)v29 + (_WORD)dword_CBEF4) & 0x1FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_4]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_18]
        faddp   st(1), st
        fst     st(3)
        fmul    flt_CBD5C
        fxch    st(3)
        fmul    flt_CBCC0
      }
      __asm
      {
        fadd    flt_CBFFC
        fxch    st(1)
        fadd    flt_CBFE8
        fld     flt_CBFFC
        fmul    flt_CBCF8
      }
      __asm { faddp   st(1), st }
      v14 = ((_WORD)v5 + (_WORD)dword_CBF24) & 0x1FFF;
      v15 = ((_WORD)v5 + (_WORD)dword_CBF10) & 0x1FFF;
      __asm { fstp    dword ptr [esi+eax*4] }
      *(float *)(_ESI + 4 * v14) = _ET1;
      __asm { fstp    dword ptr [esi+edx*4] }
      *(float *)(_ESI + 4 * v15) = _ET1;
      _EAX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF04) & 0x1FFF;
      _EDX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF08) & 0x1FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_20]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_24]
        faddp   st(1), st
        fmul    flt_CBD3C
        faddp   st(3), st
      }
      _EAX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF1C) & 0x1FFF;
      _EDX = ((_WORD)v5 + (_WORD)v30 + (_WORD)dword_CBF20) & 0x1FFF;
      __asm
      {
        fld     dword ptr [esi+eax*4]
        fmul    [ebp+var_20]
        fld     dword ptr [esi+edx*4]
        fmul    [ebp+var_24]
        faddp   st(1), st
        fmul    flt_CBD60
        faddp   st(2), st
        fmul    flt_CC068
        fstp    dword_CBFEC
        fmul    flt_CC068
        fstp    dword_CBFF0
        fld     flt_CC068
        fmul    flt_CBD18
        fadd    flt_CBD14
        fst     flt_CC068
        fcomp   ds:flt_4CFD8
        fnstsw  ax
      }
      if ( (result & 0x100) == 0 )
        flt_CC068 = 1.0;
      --v2;
      _EBX += 2;
      v5 = ((_WORD)v5 - 1) & 0x1FFF;
    }
    while ( v2 != 0 );
    dword_CC84C = v5;
  }
  return result;
}

