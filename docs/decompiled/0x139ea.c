// sub_139EA @ 0x139ea size 0x12
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_139EA(int *this)
{
  int *v1; // esi
  int v2; // ecx
  _DWORD *result; // eax

  *(this + 90) = 0;
  v1 = this + 38;
  v2 = *(this + 38);
  if ( v2 != 0 )
  {
    sub_11D36(v2);
    result = sub_11BC0(*v1);
    *v1 = 0;
  }
  return result;
}

