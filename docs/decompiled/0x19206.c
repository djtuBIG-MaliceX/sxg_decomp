// sub_19206 @ 0x19206 size 0x64
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_19206@<eax>(int result@<eax>, int a2@<esi>, int a3, int a4, int a5)
{
  int v5; // eax
  int v6; // eax

  if ( a2 != 0 )
  {
    v5 = result - 1;
    if ( v5 != 0 )
    {
      v6 = v5 - 1;
      if ( v6 != 0 )
      {
        result = v6 - 1;
        if ( result != 0 )
          return result;
        sub_27F76(1);
        sub_2A750(a3, a5, a2, a4);
      }
      else
      {
        sub_27F76(1);
        sub_2A8A5(a3, a5, a2, a4);
      }
    }
    else
    {
      sub_27F76(1);
      sub_2A961(a3, a5, a2, a4);
    }
    return sub_27F76(0);
  }
  return result;
}

