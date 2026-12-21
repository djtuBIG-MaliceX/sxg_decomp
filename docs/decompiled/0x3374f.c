// sub_3374F @ 0x3374f size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3374F(char a1, int a2)
{
  char v2; // al

  if ( *(_BYTE *)(a2 + 51) != 0 )
  {
    v2 = a1;
    if ( a1 == 0 )
      v2 = 1;
    *(_BYTE *)(a2 + 14) = v2;
  }
}

