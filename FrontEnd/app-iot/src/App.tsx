import { BrowserRouter } from 'react-router-dom';
import { Rotas } from './Rotas/Rotas';

function App(): JSX.Element {
  return (
    <BrowserRouter>
      <Rotas />
    </BrowserRouter>
  );
}

export default App;
