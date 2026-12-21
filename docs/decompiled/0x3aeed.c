// sub_3AEED @ 0x3aeed size 0x72
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_WORD *__stdcall sub_3AEED(int a1)
{
  _WORD *result; // eax
  __int16 v2; // ax
  __int16 v3; // [esp-4h] [ebp-8h]

  result = (_WORD *)(a1 + 292);
  *(_BYTE *)(*(unsigned __int16 *)(a1 + 292) + a1 + 330) = *(_BYTE *)(a1 + 313);
  if ( *(_WORD *)(a1 + 292) == 0 )
  {
    *result = 1;
    return result;
  }
  v2 = *(unsigned __int8 *)(a1 + 331) - 64;
  if ( v2 < -12 )
  {
    v3 = -12;
LABEL_7:
    v2 = v3;
    goto LABEL_8;
  }
  if ( v2 > 12 )
  {
    v3 = 12;
    goto LABEL_7;
  }
LABEL_8:
  LOWORD(dword_F5120) = v2;
  word_F511C = dword_F5124 + 100 * v2;
  result = (_WORD *)sub_3AE51();
  *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

