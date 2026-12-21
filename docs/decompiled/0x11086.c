// sub_11086 @ 0x11086 size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_11086(_DWORD *this, _DWORD *a2)
{
  _DWORD *v3; // ecx
  _DWORD *result; // eax

  v3 = (_DWORD *)*this;
  *a2 = 0;
  result = sub_104A6(v3, (int)a2);
  *this = result;
  return result;
}

