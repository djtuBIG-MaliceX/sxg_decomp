// sub_11D6C @ 0x11d6c size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_11D6C(int *this)
{
  void *v2; // ecx

  v2 = (void *)*(this + 9);
  if ( v2 != nullptr )
    sub_113E8(v2);
  return sub_11D2A(this + 1);
}

