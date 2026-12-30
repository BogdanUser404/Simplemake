# Maintainer: Bogdan Yachmenev <yachmenevbogdan350@gmail.com>
pkgname=simplemake-bin
pkgver=0.4
pkgrel=1
pkgdesc="Simple C/C++ make system"
arch=('x86_64')
url="https://github.com/BogdanUser404/Simplemake"
license=('GPL-3.0-or-later')
depends=('glibc' 'wget' 'git' 'gcc')
optdepends=('clang: alternative C/C++ compiler')
provides=('simplemake')
conflicts=('simplemake')
source=("${pkgname}-${pkgver}::${url}/releases/download/v${pkgver}/simplemake")
sha256sums=('548fa66c71c881062dd31b55a6c93ce7a598ed18e6bb78640b73cf44c964947f')

package() {
    install -Dm755 "${srcdir}/${pkgname}-${pkgver}" "${pkgdir}/usr/bin/simplemake"
}
