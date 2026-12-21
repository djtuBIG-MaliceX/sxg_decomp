// sub_33635 @ 0x33635 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33635(char a1, int a2)
{
  int result; // eax
  int i; // esi

  if ( a1 == 0 )
  {
    result = a2;
    for ( i = *(_DWORD *)(a2 + 224); i != 0; i = *(_DWORD *)(i + 40) )
    {
      if ( *(_BYTE *)(i + 7) != 0 )
      {
        sub_3952A(i);
        result = sub_37BAA(i);
      }
    }
  }
  return result;
}

