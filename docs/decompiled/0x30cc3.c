// sub_30CC3 @ 0x30cc3 size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *sub_30CC3()
{
  _DWORD *result; // eax

  result = sub_27EF4((void *)0x90);
  ++dword_E8B20;
  result[24] = 0;
  result[25] = dword_E8A0C;
  if ( dword_E8A0C != 0 )
    *(_DWORD *)(dword_E8A0C + 96) = result;
  dword_E8A0C = (int)result;
  return result;
}

