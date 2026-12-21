// sub_1168A @ 0x1168a size 0x3e0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1168A(_WORD *this, int a2, int a3, int a4, unsigned int a5, int a6)
{
  int v7; // ecx
  unsigned int *v8; // eax
  unsigned int v9; // eax
  int v10; // ebx
  unsigned __int16 *v11; // eax
  int v12; // ecx
  int v13; // ecx
  int v14; // ecx
  int v15; // ecx
  int v16; // ecx
  int v17; // ecx
  unsigned int v18; // ecx
  unsigned int v19; // ecx
  unsigned int v20; // ecx
  unsigned int v21; // ecx
  unsigned int v22; // ecx
  unsigned int v23; // ecx
  unsigned int v24; // ecx
  unsigned int v25; // ecx
  unsigned int v26; // ecx
  unsigned int v27; // eax
  unsigned int v28; // eax
  int v30; // edi
  int v31; // eax
  int v32; // eax
  int v33; // eax
  int v34; // eax
  int v35; // eax
  int v36; // eax
  int v37; // eax
  unsigned __int16 *v38; // [esp+Ch] [ebp-4h]
  unsigned int v39; // [esp+20h] [ebp+10h]
  unsigned int *v40; // [esp+28h] [ebp+18h]

  v7 = a3;
  v8 = *(unsigned int **)(a3 + 4 * a4);
  if ( a6 != 0 )
  {
    v40 = *(unsigned int **)(a3 + 4 * a4);
    if ( v8 != nullptr )
    {
      do
      {
        v9 = *v40;
        if ( *v40 != 0 )
        {
          if ( v9 >= *(_DWORD *)(a2 + 8) )
            return -2005397210;
          v10 = *(_DWORD *)(v7 + 4 * v9);
          v39 = 0;
          if ( *(_DWORD *)(v10 + 4) != 0 )
          {
            v38 = (unsigned __int16 *)(v10 + 8);
            do
            {
              v11 = v38;
              v12 = *v38;
              v38 += 6;
              if ( v12 != 0 )
              {
                v13 = v12 - 1;
                if ( v13 != 0 )
                {
                  v14 = v13 - 1;
                  if ( v14 != 0 )
                  {
                    v15 = v14 - 1;
                    if ( v15 != 0 )
                    {
                      if ( v15 == 2 && v11[2] == 3 )
                        *(this + 15) = v11[5];
                    }
                    else
                    {
                      v16 = v11[2];
                      if ( v16 == 519 )
                      {
                        *(this + 29) = v11[5];
                      }
                      else if ( v16 == 779 )
                      {
                        *(this + 13) = v11[5];
                      }
                    }
                  }
                  else
                  {
                    v17 = v11[2];
                    if ( v17 == 518 )
                    {
                      *(this + 28) = v11[5];
                    }
                    else if ( v17 == 778 )
                    {
                      *(this + 12) = v11[5];
                    }
                  }
                }
                else if ( v11[1] != 0 )
                {
                  if ( v11[1] == 129 )
                  {
                    if ( v11[2] == 1 )
                    {
                      *(this + 40) = (unsigned int)(10 * *((_DWORD *)v11 + 2)) >> 16;
                    }
                    else if ( v11[2] == 3 )
                    {
                      *(this + 41) = v11[5];
                    }
                  }
                }
                else if ( v11[2] == 1 )
                {
                  *(this + 42) = (unsigned int)(10 * *((_DWORD *)v11 + 2)) >> 16;
                }
                else if ( v11[2] == 3 )
                {
                  *(this + 43) = v11[5];
                }
              }
              else
              {
                v18 = v11[2];
                if ( v18 > 0x209 )
                {
                  v23 = v18 - 522;
                  if ( v23 != 0 )
                  {
                    v24 = v23 - 256;
                    if ( v24 != 0 )
                    {
                      v25 = v24 - 1;
                      if ( v25 != 0 )
                      {
                        v26 = v25 - 2;
                        if ( v26 != 0 )
                        {
                          if ( v26 == 1 )
                            *(this + 14) = v11[5];
                        }
                        else
                        {
                          *((_DWORD *)this + 4) = sub_11606(*((_DWORD *)v11 + 2), a5);
                          *((_DWORD *)this + 5) = 0;
                        }
                      }
                      else
                      {
                        *((_DWORD *)this + 2) = sub_11606(*((_DWORD *)v11 + 2), a5);
                        *((_DWORD *)this + 3) = 0;
                      }
                    }
                    else
                    {
                      *(_DWORD *)this = sub_11606(*((_DWORD *)v11 + 2), a5);
                      *((_DWORD *)this + 1) = 0;
                    }
                  }
                  else
                  {
                    *(this + 30) = v11[5];
                  }
                }
                else if ( v18 == 521 )
                {
                  *((_DWORD *)this + 12) = sub_11606(*((_DWORD *)v11 + 2), a5);
                  *((_DWORD *)this + 13) = 0;
                }
                else
                {
                  v19 = v18 - 4;
                  if ( v19 != 0 )
                  {
                    v20 = v19 - 256;
                    if ( v20 != 0 )
                    {
                      v21 = v20 - 1;
                      if ( v21 != 0 )
                      {
                        v22 = v21 - 257;
                        if ( v22 != 0 )
                        {
                          if ( v22 == 1 )
                          {
                            *((_DWORD *)this + 10) = sub_11606(*((_DWORD *)v11 + 2), a5);
                            *((_DWORD *)this + 11) = 0;
                          }
                        }
                        else
                        {
                          *((_DWORD *)this + 8) = sub_11606(*((_DWORD *)v11 + 2), a5);
                          *((_DWORD *)this + 9) = 0;
                        }
                      }
                      else
                      {
                        *((_DWORD *)this + 18) = sub_11606(*((_DWORD *)v11 + 2), a5);
                        *((_DWORD *)this + 19) = 0;
                      }
                    }
                    else
                    {
                      *((_DWORD *)this + 16) = sub_11646(*((_DWORD *)v11 + 2), a5);
                    }
                  }
                  else
                  {
                    *(this + 47) = (*((int *)v11 + 2) >> 12) / 125;
                  }
                }
              }
              ++v39;
            }
            while ( v39 < *(_DWORD *)(v10 + 4) );
            v7 = a3;
          }
        }
        v27 = v40[2];
        if ( v27 != 0 )
        {
          if ( v27 >= *(_DWORD *)(a2 + 8) )
            return -2005397210;
          v40 = *(unsigned int **)(v7 + 4 * v27);
        }
        else
        {
          v40 = nullptr;
        }
      }
      while ( v40 != nullptr );
    }
  }
  else
  {
    v28 = *v8;
    if ( v28 != 0 )
    {
      if ( v28 >= *(_DWORD *)(a2 + 8) )
        return -2005397210;
      v30 = *(_DWORD *)(a3 + 4 * v28);
      *((_DWORD *)this + 16) = sub_11646(*(_DWORD *)v30, a5);
      v31 = sub_11606(*(_DWORD *)(v30 + 4), a5);
      *((_DWORD *)this + 19) = 0;
      *((_DWORD *)this + 18) = v31;
      *(this + 42) = (unsigned int)(10 * *(_DWORD *)(v30 + 8)) >> 16;
      *(this + 43) = *(_WORD *)(v30 + 14);
      *(this + 40) = (unsigned int)(10 * *(_DWORD *)(v30 + 16)) >> 16;
      *(this + 41) = *(_WORD *)(v30 + 22);
      v32 = sub_11606(*(_DWORD *)(v30 + 24), a5);
      *((_DWORD *)this + 9) = 0;
      *((_DWORD *)this + 8) = v32;
      v33 = sub_11606(*(_DWORD *)(v30 + 28), a5);
      *((_DWORD *)this + 11) = 0;
      *((_DWORD *)this + 10) = v33;
      *(this + 30) = *(_WORD *)(v30 + 34);
      v34 = sub_11606(*(_DWORD *)(v30 + 36), a5);
      *((_DWORD *)this + 13) = 0;
      *((_DWORD *)this + 12) = v34;
      *(this + 28) = *(_WORD *)(v30 + 42);
      *(this + 29) = *(_WORD *)(v30 + 46);
      *(this + 13) = *(_WORD *)(v30 + 70);
      *(this + 15) = *(_WORD *)(v30 + 74);
      *(this + 12) = *(_WORD *)(v30 + 66);
      v35 = sub_11606(*(_DWORD *)(v30 + 48), a5);
      *((_DWORD *)this + 1) = 0;
      *(_DWORD *)this = v35;
      v36 = sub_11606(*(_DWORD *)(v30 + 52), a5);
      *((_DWORD *)this + 3) = 0;
      *((_DWORD *)this + 2) = v36;
      *(this + 14) = *(_WORD *)(v30 + 58);
      v37 = sub_11606(*(_DWORD *)(v30 + 60), a5);
      *((_DWORD *)this + 5) = 0;
      *((_DWORD *)this + 4) = v37;
      *(this + 47) = (*(int *)(v30 + 76) >> 12) / 125;
    }
  }
  sub_113CC((int)this);
  return 0;
}

