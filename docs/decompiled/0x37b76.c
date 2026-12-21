// sub_37B76 @ 0x37b76 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37B76(int a1)
{
  char result; // al

  result = sub_37B39(a1);
  if ( *(_BYTE *)(a1 + 3) != 1 )
  {
    sub_365BE(a1);
    return sub_360C3(a1);
  }
  return result;
}

