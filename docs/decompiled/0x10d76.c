// sub_10D76 @ 0x10d76 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10D76(_DWORD *this, unsigned int a2, unsigned int a3)
{
  _DWORD *v4; // ecx

  *(this + 2) = 0;
  *(this + 3) = 0;
  sub_10CF0((int)this, a2);
  sub_10982(this, a3);
  sub_109A6(v4);
  return 0;
}

