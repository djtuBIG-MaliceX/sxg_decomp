// sub_13510 @ 0x13510 size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13510(int a1)
{
  void *v1; // ecx

  v1 = *(void **)(a1 + 4);
  if ( v1 != nullptr )
    return sub_1333C(v1, a1);
  else
    return -1073741811;
}

