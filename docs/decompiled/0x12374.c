// sub_12374 @ 0x12374 size 0x69
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void sub_12374()
{
  _DWORD *v0; // eax
  int i; // edi
  _DWORD *v2; // eax
  _DWORD *v3; // ecx

  if ( P == nullptr )
  {
    v0 = sub_10876(4u, NonPagedPool, 0x4C536D44u);
    if ( v0 != nullptr )
      *v0 = 0;
    else
      v0 = nullptr;
    P = v0;
    if ( v0 != nullptr )
    {
      *v0 = 0;
      for ( i = 1000; i != 0; --i )
      {
        v2 = sub_10876(0x18u, NonPagedPool, 0x4D536D44u);
        if ( v2 != nullptr )
        {
          *v2 = 0;
          v2[2] = 0;
          v2[3] = 0;
          v2[4] = 0;
        }
        else
        {
          v2 = nullptr;
        }
        if ( v2 != nullptr )
        {
          v3 = P;
          *v2 = *(_DWORD *)P;
          *v3 = v2;
        }
      }
    }
  }
}

