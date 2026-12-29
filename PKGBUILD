# Maintainer: Bogdan Yachmenev <yachmenevbogdan350@gmail.com>
pkgname=simplemake-bin
pkgver=0.3.1
pkgrel=1
pkgdesc="Simple C/C++ make system"
arch=('x86_64')
url="https://github.com/BogdanUser404/Simplemake"
license=('GPL-3.0-or-later')
depends=('glibc' 'wget' 'git', 'gcc')
optdepends=('gcc: default C compiler used by simplemake')
provides=('simplemake')
conflicts=('simplemake')
source=("${pkgname}-${pkgver}::${url}/releases/download/v${pkgver}/simplemake")
sha256sums=('556577533ad743ca6899d72dc34ba60752ad9da0570fc74d7c13111801916e99')

package() {
    install -Dm755 "${srcdir}/${pkgname}-${pkgver}" "${pkgdir}/usr/bin/simplemake"
}
