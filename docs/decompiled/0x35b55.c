// sub_35B55 @ 0x35b55 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_35B55(int a1)
{
  __int16 v1; // si
  __int16 result; // ax
  __int16 v3; // si

  v1 = *(_WORD *)(a1 + 26);
  result = sub_343C3(*(_DWORD *)(a1 + 36));
  v3 = result + v1;
  if ( v3 <= 2048 )
    v3 = 1;
  if ( v3 > 4095 )
    v3 = 4095;
  word_F45B4 = v3 & 0x7FF;
  byte_F45B6 = 65;
  return result;
}

