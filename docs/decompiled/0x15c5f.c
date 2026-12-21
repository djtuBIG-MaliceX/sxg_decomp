// sub_15C5F @ 0x15c5f size 0xa7
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_15C5F@<eax>(int a1@<esi>, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // esi
  int v8; // [esp+4h] [ebp-24h] BYREF
  int v9; // [esp+8h] [ebp-20h]

  sub_15469(&v8);
  sub_15BD3(a1, &v8);
  if ( (byte_5738C & 0xEF) != 0 )
  {
    if ( v9 != 0 )
    {
      if ( v9 == 1 )
      {
        v6 = 22050;
      }
      else if ( v9 == 2 )
      {
        v6 = 44100;
      }
      else
      {
        v6 = a6;
      }
    }
    else
    {
      v6 = 11025;
    }
    sub_15B50(v6, 33, (char *)v6, 0);
    sub_15B50(v6, 4, (char *)3, 1);
    sub_15B50(v6, 4, (char *)0x398, 1);
  }
  else
  {
    if ( v9 != 0 )
    {
      if ( v9 == 1 || v9 == 2 )
        v6 = 22050;
      else
        v6 = a6;
    }
    else
    {
      v6 = 11025;
    }
    sub_15B50(v6, 33, (char *)v6, 0);
    sub_15B50(v6, 4, (char *)3, 0);
    sub_15B50(v6, 4, (char *)0x398, 0);
  }
  return v6;
}

