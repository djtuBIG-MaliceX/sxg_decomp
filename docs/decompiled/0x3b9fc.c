// sub_3B9FC @ 0x3b9fc size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B9FC(int a1)
{
  int result; // eax

  result = a1;
  switch ( *(_BYTE *)(a1 + 313) )
  {
    case 6:
      *(_DWORD *)(a1 + 284) = sub_3B92E;
      break;
    case 8:
      *(_DWORD *)(a1 + 284) = sub_3D769;
      break;
    case 9:
      *(_DWORD *)(a1 + 284) = sub_3B8A9;
      break;
    default:
      *(_DWORD *)(a1 + 284) = sub_34EBC;
      break;
  }
  return result;
}

