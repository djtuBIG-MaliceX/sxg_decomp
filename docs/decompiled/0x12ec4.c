// sub_12EC4 @ 0x12ec4 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_12EC4(_DWORD *this, int a2)
{
  _DWORD *v3; // edi

  v3 = this + 1;
  sub_13C5E(a2);
  *(this + 4) = 0;
  *this = &off_40974;
  *v3 = &off_40964;
  sub_1372C(this + 22);
  return this;
}

