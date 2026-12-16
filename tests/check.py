#!/usr/bin/env python3
import os,subprocess
from pathlib import Path
p=Path(__file__).resolve().parents[1]
(p/'build').mkdir(exist_ok=True)
subprocess.run([os.environ.get('CXX','c++'),'-std=c++11','-O2','-Wall','-Wextra','-I.', 'tests/check.cpp','util.cpp','opt.cpp','ibarra_kim_1.cpp','ibarra_kim_2.cpp','popelka.cpp','-o','build/check'],cwd=p,check=True)
subprocess.run([str(p/'build/check')],check=True,timeout=30)
for args in [['3','2','n'],['3','2','y','y','42']]:
    subprocess.run([str(p/'makespan')]+args,check=True,timeout=10,capture_output=True)
for args in [[],['0','2','n'],['-1','2','y'],['abc','2','y']]:
    assert subprocess.run([str(p/'makespan')]+args,capture_output=True,timeout=5).returncode!=0,args
print('PASS CLI examples and invalid dimensions')

import re
def seeded_makespans():
    r=subprocess.run([str(p/'makespan'),'4','3','y','y','42'],check=True,text=True,capture_output=True,timeout=10)
    return re.findall(r'^(.+) avg makespan: (.+)$',r.stdout,re.M)
a=seeded_makespans();b=seeded_makespans()
assert len(a)==4 and a==b,(a,b)
print('PASS seeded trial repeatability')
