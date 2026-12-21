// sub_10982 @ 0x10982 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10982(_DWORD *this, unsigned int a2)
{
  int v2; // edx
  int v3; // eax

  v2 = *(this + 31);
  if ( v2 + 1 != a2 )
  {
    v3 = a2 > 1;
    if ( v3 != v2 )
      *(this + 31) = v3;
  }
  return 0;
}

