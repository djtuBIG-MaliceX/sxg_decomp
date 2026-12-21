// sub_36C58 @ 0x36c58 size 0x59
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_36C58@<ax>(__int16 result@<ax>)
{
  char *v1; // esi
  int v2; // ebx

  v1 = (char *)&unk_D3A80 + 148 * result;
  if ( v1[7] != 0 )
  {
    result = (unsigned __int8)v1[128];
    if ( v1[128] != 0 )
    {
      v2 = (unsigned __int8)v1[128];
      do
      {
        sub_37C4D(v1);
        result = sub_3952A(v1);
        v1[134] = 0;
        v1[135] = 0;
        v1 = (char *)&unk_D3A80 + 148 * *((__int16 *)v1 + 65);
        --v2;
      }
      while ( v2 != 0 );
    }
  }
  return result;
}

