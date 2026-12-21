// sub_104A6 @ 0x104a6 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_104A6(_DWORD *this, int a2)
{
  _DWORD *result; // eax
  _DWORD *v3; // esi
  _DWORD *v4; // edx

  result = this;
  if ( this == nullptr )
    return (_DWORD *)a2;
  v3 = (_DWORD *)*this;
  v4 = this;
  while ( v3 != nullptr )
  {
    v4 = v3;
    v3 = (_DWORD *)*v3;
  }
  *v4 = a2;
  return result;
}

