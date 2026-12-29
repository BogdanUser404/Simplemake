# Maintainer: Bogdan Yachmenev <yachmenevbogdan350@gmail.com>
pkgname=simplemake-bin
pkgver=0.3.2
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
sha256sums=('f43c07deab2bb0eb13e8c772e700201aeaed1a10b636c1b1fd5bb9cf9cf516a9')

package() {
    install -Dm755 "${srcdir}/${pkgname}-${pkgver}" "${pkgdir}/usr/bin/simplemake"
}
