// https://rubiks-cube-solver.com/2x2/


root =  document.querySelector(".editcolor0") ??
        document.querySelector(".editcolor4") ??
        document.querySelector("#wrapCube")

is3x3 = root.id === "wrapCube"

result = ""
COLORS = "RGWYBO"

function printFaceColors(div) {
    if (is3x3) {
        skip = 0
        for (const c of div.children) {
            if (skip++ < 2) continue
        // console.log(c.className)
            const color = c.className.charAt(5)
            // console.log(color)
            result += COLORS[parseInt(color) - 1]
        }
    } else {

    // console.log(div.className)
        for (const c of div.children) {
        // console.log(c.className)
            const color = c.className.charAt(3)
            result += COLORS[parseInt(color)]
        }
    }
}


for (const face of root) {
    printFaceColors(face)
}

if (is3x3) {
    console.log(result)
} else {
    console.log(result.substring(0, 24))
}



