// sub_3028A @ 0x3028a size 0x50
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3028A(int a1, _DWORD *a2)
{
  unsigned int v2; // esi
  int v3; // ecx

  v2 = a2[2];
  v3 = 0;
  if ( v2 != 0 )
  {
    while ( a2[v3 + 4] < a2[3] )
    {
      if ( ++v3 >= v2 )
        goto LABEL_4;
    }
    return -2005397204;
  }
  else
  {
LABEL_4:
    if ( *a2 == 1 )
    {
      return sub_31724(a1, a2);
    }
    else if ( *a2 == 2 )
    {
      return sub_3024C(a1, (int)a2);
    }
    else
    {
      return -2005397203;
    }
  }
}

