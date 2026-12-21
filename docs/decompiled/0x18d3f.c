// sub_18D3F @ 0x18d3f size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_18D3F@<eax>(int result@<eax>, int a2@<ecx>, float *a3, _DWORD *a4, float *a5)
{
  if ( result != 0 )
  {
    if ( a2 != 1 )
    {
      if ( a2 != 2 )
      {
        if ( a2 == 3 )
          return sub_18995(result, a3, (int)a4, a5);
      }
      else
      {
        return sub_18AC7(result, a3, a4, a5);
      }
    }
    else
    {
      return sub_18B5A(a3, a4, a5, result);
    }
  }
  return result;
}

