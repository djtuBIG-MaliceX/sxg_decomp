// sub_104CC @ 0x104cc size 0x32
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_104CC(_DWORD *this, _DWORD *a2)
{
  _DWORD *result; // eax
  _DWORD *v3; // ecx
  _DWORD *v4; // edx

  result = this;
  if ( a2 == this )
    return (_DWORD *)*this;
  v3 = nullptr;
  v4 = result;
  if ( result != nullptr )
  {
    do
    {
      if ( v4 == a2 )
        break;
      v3 = v4;
      v4 = (_DWORD *)*v4;
    }
    while ( v4 != nullptr );
    if ( v4 != nullptr )
    {
      *v3 = *v4;
      *v4 = 0;
    }
  }
  return result;
}

