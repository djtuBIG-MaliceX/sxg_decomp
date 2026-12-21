// sub_2FA9A @ 0x2fa9a size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_2FA9A()
{
  int result; // eax
  _WORD *v1; // ecx

  result = *(_DWORD *)dword_E8C80;
  if ( *(_DWORD *)dword_E8C80 != 0 )
  {
    v1 = (_WORD *)(*(_DWORD *)(dword_E8C80 + 4) + 2);
    do
    {
      *v1 = 0;
      v1 += 2;
      --result;
    }
    while ( result != 0 );
  }
  return result;
}

