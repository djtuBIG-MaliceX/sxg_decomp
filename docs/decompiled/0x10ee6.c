// sub_10EE6 @ 0x10ee6 size 0x66
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_10EE6@<ax>(__int16 a1@<ax>, __int16 a2@<cx>, char **a3@<edi>)
{
  __int16 v3; // bx
  unsigned __int16 v4; // cx
  int j; // esi
  int v6; // eax
  char *v7; // eax
  __int16 i; // si
  char *v9; // ecx

  v3 = a2;
  if ( a2 <= a1 )
  {
    for ( i = a1 - a2; i > 0; --i )
    {
      v9 = *a3;
      if ( *a3 == nullptr )
      {
        v3 += i;
        return v3;
      }
      *a3 = *(char **)v9;
      *(_DWORD *)v9 = 0;
      sub_10EC4(v9, 1);
    }
  }
  else
  {
    v4 = a2 - a1;
    if ( v4 != 0 )
    {
      for ( j = v4; j != 0; --j )
      {
        v6 = sub_12230(0x198u);
        if ( v6 != 0 )
          v7 = (char *)sub_139FC(v6);
        else
          v7 = nullptr;
        if ( v7 != nullptr )
        {
          *(_DWORD *)v7 = *a3;
          *a3 = v7;
        }
      }
    }
  }
  return v3;
}

