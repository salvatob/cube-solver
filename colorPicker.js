// https://rubiks-cube-solver.com/2x2/
// https://rubiks-cube-solver.com/3x3/


root =  document.querySelector(".editcolor0") ??
        document.querySelector(".editcolor4") ??
        document.querySelector("#wrapCube")

root=root.children
is3x3 = root.id === "wrapCube"
result = ""
COLORS = "RGWYBO"
function printFaceColors(div) {
    if (is3x3) {
        skip = 0
        for (const c of div.children) {
            if (skip++ < 2) continue
            const color = c.className.charAt(5)
            result += COLORS[parseInt(color) - 1]
        }
    } else {
        for (const c of div.children) {
            const color = c.className.charAt(3)
            result += COLORS[parseInt(color)]
        }
    }
}

for (const face of root) printFaceColors(face)
console.log(is3x3 ? result : result.substring(0, 24))

