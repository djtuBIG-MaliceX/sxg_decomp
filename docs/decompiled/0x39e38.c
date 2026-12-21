// sub_39E38 @ 0x39e38 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_39E38(int a1)
{
  int i; // esi

  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 2) != 0 )
    {
      sub_3CFE4(i);
      sub_3614D(i);
    }
  }
}

