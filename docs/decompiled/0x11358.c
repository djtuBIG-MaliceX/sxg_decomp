// sub_11358 @ 0x11358 size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11358(unsigned int *this, unsigned int a2)
{
  *(this + 22) = a2;
  sub_110C0(this + 16, a2);
  sub_111CE(this);
  return sub_111CE(this + 8);
}

