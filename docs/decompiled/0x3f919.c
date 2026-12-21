// sub_3F919 @ 0x3f919 size 0x4f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F919(int a1)
{
  int result; // eax
  int v2; // ecx

  result = a1;
  v2 = *(_BYTE *)(a1 + 304) & 0xF0;
  if ( (*(_BYTE *)(a1 + 304) & 0xF0) != 0 )
  {
    if ( v2 == 16 || v2 == 32 || v2 == 48 )
      *(_DWORD *)(a1 + 284) = sub_3B5BB;
    else
      *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
  else
  {
    *(_BYTE *)(a1 + 323) = 1;
    *(_DWORD *)(a1 + 284) = sub_34E5C;
  }
  return result;
}

