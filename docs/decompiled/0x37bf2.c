// sub_37BF2 @ 0x37bf2 size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37BF2(int a1)
{
  char result; // al

  if ( *(_BYTE *)(a1 + 3) == 0 || *(_BYTE *)(a1 + 141) != 0 )
  {
    sub_3952A(a1);
    return sub_37B76(a1);
  }
  return result;
}

