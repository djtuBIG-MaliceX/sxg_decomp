// sub_10912 @ 0x10912 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10912(int this, void *a2)
{
  if ( a2 == nullptr )
    return -2147467261;
  qmemcpy(a2, (const void *)(this + 64), 24);
  return 0;
}

