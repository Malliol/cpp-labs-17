# Строки исходных .cpp и доступные после них выражения.
points={
'11':{9:'e',11:'x',13:'x y',15:'x y',19:'x y',22:'x y U',23:'x y U V',25:'U V'},
'12':{10:'y',16:'i x y',20:'x y s q',25:'x y Z',28:'x y Z',31:'i x y ok (ok?Z:0)'},
'13':{12:'a',14:'a b',16:'a b c',18:'xN',20:'xN xK',22:'xN xK dx',34:'Ac Bc Cc flagReal',40:'i x',46:'x F',50:'x F error',54:'x F error',60:'i x error F flagReal'},
'21':{12:'i a[i]',18:'count',20:'i a[i] count',25:'i a[i] last',30:'i a[i] sum',36:'i a[i] k',38:'i a[i] k',41:'i b[i]'},
'22':{13:'i j a[i][j]',23:'k mx mi mj',29:'k i j mx mi mj',33:'k a[k][k] mi mj a[mi][mj]',46:'i j a[i][j] positive',47:'i positive row'},
'31':{15:'s',23:'i cur n',33:'i j words[i] first',37:'i j words[i] cnt',40:'words[i] cnt found',43:'n found'},
'41':{19:'n',28:'i a[i]',33:'n key',36:'i a[i] key pos',47:'n pos',53:'n key',58:'n c[n]',61:'n',11:'i a[i]'},
'51':{37:'seed',10:'i arr[i] lo hi',27:'i d r count arr[i]',42:'c1',46:'c1 c2'},
'61':{41:'text',44:'word',56:'i m word result',67:'m word result',69:'m result',73:'k pos[k] word'},
'71':{50:'num',54:'num text',60:'i num SPRAVOCHNIK[i].number',63:'i num found',70:'i text',73:'num found text'},
'81':{33:'i SPISOK[i].NAME',35:'i SPISOK[i].ZNAK',45:'i m y leap d[0]',55:'i j t.NAME',58:'i j',60:'i SPISOK[j+1].NAME',69:'month',79:'i month SPISOK[i].NAME found',81:'month found'},
'91':{26:'det n',30:'k p',41:'k d det',47:'k i f',176:'op',180:'op',**{j:'op a b' for j in [*range(181,196),197,198,199,201,202,203,212]}}
}
wrap={'21':[12,20,25,30,36,38,41],'22':[13,46],'31':[33,37],'41':[11,28,36],'51':[10]}
header=r'''
#include <sstream>
#include <iostream>
__attribute__((import_module("debug"),import_name("step"))) extern void recordStep(int,const char*,int);
static int steps=0;
'''
def instrument(src,id):
 lines=src.splitlines()
 for n,names in points[id].items():
  line,sep,comment=lines[n-1].partition('//')
  vals=''.join(' << "'+v+' = " << '+v+' << "\\n"' for v in names.split())
  hook=' if(steps<501){ ++steps; std::ostringstream snap; snap << std::boolalpha << std::setprecision(9)'+vals+'; auto str=snap.str(); std::cout.flush(); recordStep('+str(n)+',str.data(),str.size()); }'
  if id=='91' and n>180:
   assert 'break;' in line
   line=line.replace('break;',hook+' break;')
  elif n in wrap.get(id,[]):line='{'+line+hook+'}'
  else:line+=hook
  lines[n-1]=line+sep+comment
 return header+'#include <iomanip>\n'+'\n'.join(lines)+'\n'


