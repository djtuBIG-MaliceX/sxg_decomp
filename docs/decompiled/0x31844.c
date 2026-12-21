// sub_31844 @ 0x31844 size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_31844()
{
  __int16 result; // ax
  int v1; // [esp-4h] [ebp-4h]

  result = word_EB784;
  if ( (unsigned __int16)word_EB784 > 1u )
  {
    v1 = dword_EB780;
    *(_DWORD *)dword_EB780 = ((unsigned __int16)word_EB784 - 1) / 2;
    return sub_15EE8(12, (_BYTE *)0x80000000, v1);
  }
  return result;
}

