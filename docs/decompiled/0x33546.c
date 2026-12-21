// sub_33546 @ 0x33546 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33546(int a1)
{
  int i; // esi
  int result; // eax

  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 7) != 0 )
    {
      sub_3952A(i);
      result = sub_37BAA(i);
    }
  }
  *(_BYTE *)(a1 + 218) = 0;
  *(_BYTE *)(a1 + 213) = 0;
  *(_BYTE *)(a1 + 203) = 60;
  return result;
}

