# Maintainer: Bogdan Yachmenev <yachmenevbogdan350@gmail.com>
pkgname=simplemake-bin
pkgver=0.3.1
pkgrel=1
pkgdesc="Simple C/C++ make system"
arch=('x86_64')
url="https://github.com/BogdanUser404/Simplemake"
license=('GPL-3.0-or-later')
depends=('glibc' 'wget' 'git')
optdepends=('gcc: default C compiler used by simplemake')
provides=('simplemake')
conflicts=('simplemake')
source=("${pkgname}-${pkgver}::${url}/releases/download/v${pkgver}/simplemake")
sha256sums=('3be3949c0f2e0478c35dae6bd17f85d4eaf3883358080c967ddf5eaa4fb5ee1f')

package() {
    install -Dm755 "${srcdir}/${pkgname}-${pkgver}" "${pkgdir}/usr/bin/simplemake"
}
