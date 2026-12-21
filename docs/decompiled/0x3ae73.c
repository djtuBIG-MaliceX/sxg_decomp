// sub_3AE73 @ 0x3ae73 size 0x7a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_WORD *__stdcall sub_3AE73(int a1)
{
  _WORD *result; // eax

  result = (_WORD *)(a1 + 292);
  *(_BYTE *)(*(unsigned __int16 *)(a1 + 292) + a1 + 330) = *(_BYTE *)(a1 + 313);
  if ( *(_WORD *)(a1 + 292) != 0 )
  {
    LOWORD(dword_F5124) = 100 * (*(unsigned __int8 *)(a1 + 330) + ((*(unsigned __int8 *)(a1 + 331) - 64) << 7)) / 0x2000;
    word_F511C = dword_F5124 + 100 * dword_F5120;
    result = (_WORD *)sub_3AE51();
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
  else
  {
    *result = 1;
  }
  return result;
}

