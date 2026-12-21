// sub_1343E @ 0x1343e size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1343E(int a1)
{
  int v1; // ecx

  v1 = *(_DWORD *)(a1 + 4);
  if ( v1 != 0 )
    return sub_1312A(v1, a1);
  else
    return -1073741811;
}

