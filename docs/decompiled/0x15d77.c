// sub_15D77 @ 0x15d77 size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_15D77(_BYTE *a1)
{
  _BYTE *v1; // ecx
  int v2; // edx

  v1 = a1;
  v2 = 92;
  if ( (a1[44] & 0x10) != 0 )
  {
    do
    {
      *v1++ ^= 0xEBu;
      --v2;
    }
    while ( v2 != 0 );
    sub_15D50(a1, 5);
  }
  else
  {
    do
    {
      *v1++ ^= 0xACu;
      --v2;
    }
    while ( v2 != 0 );
    sub_15D50(a1, 1);
  }
}

