// sub_1159C @ 0x1159c size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __thiscall sub_1159C(_DWORD *this, unsigned int a2)
{
  _DWORD *i; // esi

  for ( i = (_DWORD *)*(this + 1); i != nullptr; i = (_DWORD *)*i )
    sub_1158C(i, a2);
}

