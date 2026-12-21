// sub_12DE8 @ 0x12de8 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12DE8(int a1)
{
  int v1; // edi

  v1 = sub_12908((_DWORD *)a1, 4u, 0);
  if ( v1 >= 0 && sub_10932(**(_DWORD **)(a1 + 32), 0, 0) < 0 )
  {
    *(_DWORD *)(a1 + 28) = 0;
    return -1073741823;
  }
  return v1;
}

