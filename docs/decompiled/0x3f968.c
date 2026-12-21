// sub_3F968 @ 0x3f968 size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F968(int a1)
{
  int result; // eax

  result = a1;
  if ( (*(_BYTE *)(a1 + 304) & 0xF0) == 0x10 )
    *(_DWORD *)(a1 + 284) = sub_3B5BB;
  else
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

