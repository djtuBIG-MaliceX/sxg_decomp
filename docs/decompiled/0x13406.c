// sub_13406 @ 0x13406 size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13406(int a1)
{
  if ( *(_DWORD *)(a1 + 4) != 0 )
    return sub_13022(a1);
  else
    return -1073741811;
}

