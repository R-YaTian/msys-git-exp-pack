pkgname=msys-git-exp-pack
pkgver=2.55.0
pkgrel=1
pkgdesc='An extension package that makes MSYS git easier to use on Windows'
arch=('any')
url='https://github.com/R-YaTian/msys-git-exp-pack'
license=('GPL-2.0-or-later')
depends=('git')
makedepends=('gcc')
source=('gitgui' 'gitgui.cmd' 'gitk.cmd' 'git_wrapper.c')
sha256sums=('SKIP' 'SKIP' 'SKIP' 'SKIP')

build() {
	gcc -O2 -s -Wall -Wextra -o git_exp.exe git_wrapper.c
}

package() {
	install -Dm755 "$srcdir/gitgui" "$pkgdir/usr/bin/gitgui"
	install -Dm755 "$srcdir/gitgui.cmd" "$pkgdir/usr/bin/gitgui.cmd"
	install -Dm755 "$srcdir/gitk.cmd" "$pkgdir/usr/bin/gitk.cmd"
	install -Dm755 "$srcdir/git_exp.exe" "$pkgdir/usr/bin/git_exp.exe"
}
