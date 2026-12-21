// sub_1352C @ 0x1352c size 0x29
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_1352C(_DWORD *this, int a2)
{
  _DWORD *v3; // edi

  v3 = this + 1;
  sub_13C5E(a2);
  *v3 = &off_40914;
  *this = &off_40924;
  *(this + 5) = 0;
  return this;
}

