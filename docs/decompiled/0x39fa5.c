// sub_39FA5 @ 0x39fa5 size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_39FA5(int a1, unsigned __int8 a2)
{
  unsigned __int16 v2; // ax

  v2 = *(_WORD *)(a1 + 2 * a2);
  if ( v2 == 0xFFFF )
    return &byte_4E450;
  else
    return (char *)sub_39EBB(v2, a1);
}

