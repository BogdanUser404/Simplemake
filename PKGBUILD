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
sha256sums=('267254766ca91b55224e86feb52e191b2690a60a2452788f498de34580a66047')

package() {
    install -Dm755 "${srcdir}/${pkgname}-${pkgver}" "${pkgdir}/usr/bin/simplemake"
}
