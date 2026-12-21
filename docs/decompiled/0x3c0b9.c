// sub_3C0B9 @ 0x3c0b9 size 0x8e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_3C0B9@<eax>(unsigned __int8 *a1@<eax>, unsigned __int8 a2@<dl>)
{
  int v2; // eax
  unsigned __int8 v3; // cl
  unsigned __int8 v5; // bl
  int v6; // eax
  unsigned __int8 v7; // bl
  unsigned __int8 v8; // dl
  unsigned __int8 v9; // cl
  unsigned __int8 v10; // cl
  unsigned __int8 v11; // bl
  unsigned __int8 v12; // [esp-8h] [ebp-Ch]
  unsigned __int8 v13; // [esp+2h] [ebp-2h]
  unsigned __int8 v14; // [esp+3h] [ebp-1h]
  unsigned __int8 v15; // [esp+3h] [ebp-1h]

  v13 = *a1;
  if ( *a1 >= a2 )
  {
    v2 = a1[4];
    return v2 - 64;
  }
  v3 = a1[3];
  if ( v3 <= a2 )
  {
    v2 = a1[7];
    return v2 - 64;
  }
  v5 = a1[2];
  v14 = v5;
  if ( v5 == a2 )
  {
    v6 = a1[6];
    return v6 - 64;
  }
  if ( v5 > a2 )
  {
    v10 = a1[1];
    v15 = v10;
    if ( v10 == a2 )
    {
      v6 = a1[5];
      return v6 - 64;
    }
    if ( v10 > a2 )
    {
      v11 = a1[4];
      LOBYTE(a1) = a1[5];
      v8 = a2 - v13;
      v12 = v10 - v13;
      v9 = v11;
    }
    else
    {
      v9 = a1[5];
      LOBYTE(a1) = a1[6];
      v8 = a2 - v15;
      v12 = v5 - v15;
    }
  }
  else
  {
    v7 = a1[6];
    LOBYTE(a1) = a1[7];
    v8 = a2 - v14;
    v12 = v3 - v14;
    v9 = v7;
  }
  LOBYTE(a1) = (_BYTE)a1 - v9;
  return sub_3C062((int)a1, v9, v8, v12);
}

