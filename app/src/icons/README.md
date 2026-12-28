# Icons

The icons are from [Lucide](https://lucide.dev), which is under the ISC licence, with some
icons from Feather under the MIT licence. Both texts are in `LICENSE.md`. We use the same outlines at
the same line width of 1.75.

The marks in `marks.blood` are the logos of Claude, OpenAI and GitHub. They belong to their owners
and stand only for the agent or the service itself. Their paths come from T3 Code (MIT). The Botbox logo is
ours, the same as `assets/logo.svg`.

## Add an icon

1. Open the icon on lucide.dev and copy its SVG.
2. Add a name to `Icon` in `lucide.blood` and its path to `Icon.outline`. Join several paths with a
   space, and start each with a capital `M`.
3. Write a circle as `Mx-r ya r r 0 1 0 2r 0a r r 0 1 0 -2r 0`, and a line as `Mx1 y1Lx2 y2`.
4. Look at it in the gallery: `botbox --render gallery out.png`.
